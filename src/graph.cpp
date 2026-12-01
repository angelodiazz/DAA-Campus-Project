#include "../include/graph.h"

#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct EdgeRow {
    std::string fromName;
    std::string toName;
    std::string heading;
    double distance;
    double speed;
};

// Removes leading and trailing spaces, tabs, or line endings
std::string trimWhitespace(std::string text) {
    while (!text.empty() &&
           (text.front() == ' ' || text.front() == '\t' || text.front() == '\r' || text.front() == '\n')) {
        text.erase(0, 1);
    }
    while (!text.empty() &&
           (text.back() == ' ' || text.back() == '\t' || text.back() == '\r' || text.back() == '\n')) {
        text.pop_back();
    }
    return text;
}

// Strips outer double quotes if present, e.g. "Reed Hall" -> Reed Hall
std::string stripQuotes(std::string text) {
    text = trimWhitespace(text);
    if (text.size() >= 2 && text.front() == '"' && text.back() == '"') {
        text = text.substr(1, text.size() - 2);
    }
    return trimWhitespace(text);
}

// Splits one CSV line into 5 fields while respecting quotes around text fields
bool splitCsvLine(const std::string& line, std::string fields[5]) {
    int col = 0;
    bool insideQuotes = false;
    std::string current = "";

    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];

        if (ch == '"') {
            insideQuotes = !insideQuotes;
        } else if (ch == ',' && !insideQuotes) {
            if (col >= 5) {
                return false;
            }
            fields[col] = stripQuotes(current);
            col++;
            current = "";
        } else {
            current += ch;
        }
    }

    if (col != 4) {
        return false;
    }
    fields[4] = stripQuotes(current);
    return true;
}

// Combines two sorted halves arr[left..mid] and arr[mid+1..right] into sorted order
void mergeParts(std::vector<std::string>& arr, int left, int mid, int right) {
    std::vector<std::string> merged;
    merged.reserve(static_cast<size_t>(right - left + 1));

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (arr[static_cast<size_t>(i)] <= arr[static_cast<size_t>(j)]) {
            merged.push_back(arr[static_cast<size_t>(i)]);
            i++;
        } else {
            merged.push_back(arr[static_cast<size_t>(j)]);
            j++;
        }
    }

    while (i <= mid) {
        merged.push_back(arr[static_cast<size_t>(i)]);
        i++;
    }

    while (j <= right) {
        merged.push_back(arr[static_cast<size_t>(j)]);
        j++;
    }

    for (size_t k = 0; k < merged.size(); ++k) {
        arr[static_cast<size_t>(left) + k] = merged[k];
    }
}

// Recursively splits and sorts a string vector using merge sort
void mergeSortHelper(std::vector<std::string>& arr, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortHelper(arr, left, mid);
    mergeSortHelper(arr, mid + 1, right);
    mergeParts(arr, left, mid, right);
}

void sortStringsManual(std::vector<std::string>& names) {
    if (names.size() <= 1) {
        return;
    }
    mergeSortHelper(names, 0, static_cast<int>(names.size()) - 1);
}

// Scans a sorted vector in one pass and keeps only unique names
std::vector<std::string> removeDuplicatesLinear(const std::vector<std::string>& sortedNames) {
    std::vector<std::string> uniqueNames;
    if (sortedNames.empty()) {
        return uniqueNames;
    }

    uniqueNames.push_back(sortedNames[0]);
    for (size_t i = 1; i < sortedNames.size(); ++i) {
        if (sortedNames[i] != uniqueNames.back()) {
            uniqueNames.push_back(sortedNames[i]);
        }
    }
    return uniqueNames;
}

}  // namespace

bool Graph::loadCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    vertices.clear();
    adjacencyList.clear();

    std::vector<EdgeRow> rows;
    std::vector<std::string> allNames;

    std::string line;
    while (std::getline(file, line)) {
        std::string trimmedLine = trimWhitespace(line);
        if (trimmedLine.empty()) {
            continue;
        }

        std::string fields[5];
        if (!splitCsvLine(trimmedLine, fields)) {
            continue;
        }

        EdgeRow row;
        row.fromName = fields[0];
        row.toName = fields[1];
        row.heading = fields[2];

        try {
            row.distance = std::stod(fields[3]);
            row.speed = std::stod(fields[4]);
        } catch (...) {
            continue;
        }

        if (row.fromName.empty() || row.toName.empty()) {
            continue;
        }

        allNames.push_back(row.fromName);
        allNames.push_back(row.toName);
        rows.push_back(row);
    }

    if (rows.empty()) {
        return false;
    }

    sortStringsManual(allNames);
    vertices = removeDuplicatesLinear(allNames);
    adjacencyList.resize(vertices.size());

    for (size_t i = 0; i < rows.size(); ++i) {
        int fromIndex = findVertex(rows[i].fromName);
        int toIndex = findVertex(rows[i].toName);

        if (fromIndex != -1 && toIndex != -1) {
            Edge edge;
            edge.to = toIndex;
            edge.heading = rows[i].heading;
            edge.distance = rows[i].distance;
            edge.speed = rows[i].speed;

            adjacencyList[static_cast<size_t>(fromIndex)].push_back(edge);
        }
    }

    return true;
}

int Graph::vertexCount() const {
    return static_cast<int>(vertices.size());
}

int Graph::edgeCount() const {
    int count = 0;
    for (size_t i = 0; i < adjacencyList.size(); ++i) {
        count += static_cast<int>(adjacencyList[i].size());
    }
    return count;
}

int Graph::findVertex(const std::string& name) const {
    int left = 0;
    int right = static_cast<int>(vertices.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (vertices[static_cast<size_t>(mid)] == name) {
            return mid;
        }
        if (vertices[static_cast<size_t>(mid)] < name) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

const std::string& Graph::vertexName(int index) const {
    if (index < 0 || index >= static_cast<int>(vertices.size())) {
        throw std::out_of_range("Vertex index out of range");
    }
    return vertices[static_cast<size_t>(index)];
}

const std::vector<Edge>& Graph::neighbors(int index) const {
    if (index < 0 || index >= static_cast<int>(adjacencyList.size())) {
        throw std::out_of_range("Neighbor index out of range");
    }
    return adjacencyList[static_cast<size_t>(index)];
}

//used ai for trimWhitespace, stripQuotes, splitCsvLine, and the numeric conversion block in Graph::loadCSV asked 
//"Walk me through how splitCsvLine tracks insideQuotes so commas inside quoted text do not split a column"
//why? it was crashing with the normal inputs due to the spaces, quotes, and \r

//also for this area mergeParts, mergeSortHelper, sortStringsManual, and removeDuplicatesLinear
//"Trace mergeParts and removeDuplicatesLinear on a small vector with duplicate location names like {"Reed Hall", "Library", "Reed Hall"}."
//Sorting vertex names manually and deduplicating in one pass sets up the sorted array that binary search needs
