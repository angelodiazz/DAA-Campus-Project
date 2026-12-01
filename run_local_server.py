#!/usr/bin/env python3
"""Start the local FGCU Campus Routes web app."""

from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import json
import subprocess
import sys

ROOT = Path(__file__).resolve().parent
DATA_FILE = ROOT / "data" / "fgcu_campus.csv"
BUILD_DIR = ROOT / "build"
EXECUTABLE = BUILD_DIR / "DAA_Campus_Project"
if sys.platform.startswith("win"):
    EXECUTABLE = BUILD_DIR / "DAA_Campus_Project.exe"


def build_project():
    BUILD_DIR.mkdir(exist_ok=True)
    subprocess.run(["cmake", "-S", str(ROOT), "-B", str(BUILD_DIR)], check=True)
    subprocess.run(["cmake", "--build", str(BUILD_DIR), "--config", "Release"], check=True)


def run_backend(arguments):
    command = [str(EXECUTABLE), *arguments]
    completed = subprocess.run(
        command,
        cwd=str(ROOT),
        capture_output=True,
        text=True,
        timeout=60,
    )

    output = completed.stdout.strip()
    if not output:
        message = completed.stderr.strip() or "The C++ program returned no output."
        raise RuntimeError(message)

    try:
        result = json.loads(output)
    except json.JSONDecodeError as error:
        raise RuntimeError("The C++ program returned invalid JSON: " + output) from error

    if isinstance(result, dict) and "error" in result:
        raise ValueError(result["error"])
    return result


class CampusRequestHandler(BaseHTTPRequestHandler):
    def send_json(self, payload, status=200):
        body = json.dumps(payload).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        if self.path == "/api/buildings":
            try:
                buildings = run_backend(["buildings", str(DATA_FILE)])
                self.send_json({"buildings": buildings})
            except Exception as error:
                self.send_json({"error": str(error)}, 500)
            return

        if self.path in ("/", "/index.html"):
            page = ROOT / "frontend" / "index.html"
            content = page.read_bytes()
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(content)))
            self.end_headers()
            self.wfile.write(content)
            return

        self.send_json({"error": "Not found"}, 404)

    def do_POST(self):
        try:
            length = int(self.headers.get("Content-Length", "0"))
            if length <= 0 or length > 100_000:
                self.send_json({"error": "Invalid request size"}, 400)
                return
            payload = json.loads(self.rfile.read(length).decode("utf-8"))

            if self.path == "/api/route":
                start = str(payload.get("start", ""))
                destination = str(payload.get("destination", ""))
                mode = str(payload.get("mode", "distance"))
                if not start or not destination or mode not in ("distance", "time"):
                    self.send_json({"error": "Choose a start, destination, and valid route mode."}, 400)
                    return
                result = run_backend(["route", str(DATA_FILE), start, destination, mode])
                self.send_json(result)
                return

            if self.path == "/api/tour":
                start = str(payload.get("start", ""))
                stops = payload.get("stops", [])
                if not start or not isinstance(stops, list) or not 1 <= len(stops) <= 7:
                    self.send_json({"error": "Choose a start and between 1 and 7 stops."}, 400)
                    return
                if any(not isinstance(stop, str) for stop in stops):
                    self.send_json({"error": "Stop names must be text."}, 400)
                    return
                if len(set(stops)) != len(stops) or start in stops:
                    self.send_json({"error": "The start and stops must all be different."}, 400)
                    return
                result = run_backend(["tour", str(DATA_FILE), start, *stops])
                self.send_json(result)
                return

            self.send_json({"error": "Not found"}, 404)
        except ValueError as error:
            self.send_json({"error": str(error)}, 400)
        except subprocess.TimeoutExpired:
            self.send_json({"error": "The calculation took too long. Try fewer stops."}, 504)
        except Exception as error:
            self.send_json({"error": str(error)}, 500)

    def log_message(self, format_string, *args):
        print("[Campus Routes] " + format_string % args)


def main():
    if not DATA_FILE.exists():
        raise FileNotFoundError("Campus data file not found: " + str(DATA_FILE))

    print("Building the C++ Campus Routes program...")
    build_project()
    print("\nCampus Routes is ready.")
    print("Open http://127.0.0.1:8000 in your browser.")
    print("Press Control+C to stop the app.\n")

    server = ThreadingHTTPServer(("127.0.0.1", 8000), CampusRequestHandler)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nStopping Campus Routes...")
    finally:
        server.server_close()


if __name__ == "__main__":
    main()
