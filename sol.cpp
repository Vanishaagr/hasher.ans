#include <iostream>
#include <vector>
#include <cmath>
#include <map>
#include <string>
#include <fstream>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

long long convertToDecimal(const string& value, int base) {
    long long result = 0;
    for (char c : value) {
        long long digit;
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'A' && c <= 'Z') {
            digit = c - 'A' + 10;
        } else if (c >= 'a' && c <= 'z') {
            digit = c - 'a' + 10;
        } else {
            continue; 
        }
        
        if (digit >= base) {
            continue; 
        }
        
        result = result * base + digit;
    }
    return result;
}

long long findConstantTerm(const vector<pair<long long, long long>>& points) {
    long long result = 0;
    int n = points.size();
    
    for (int i = 0; i < n; i++) {
        long long xi = points[i].first;
        long long yi = points[i].second;
        
        long long numerator = yi;
        long long denominator = 1;
        
        for (int j = 0; j < n; j++) {
            if (i != j) {
                long long xj = points[j].first;
                numerator *= (0 - xj); 
                denominator *= (xi - xj);  
            }
        }
        
        result += numerator / denominator;
    }
    
    return result;
}

map<int, pair<int, string>> readJsonFile(const string& filename, int& n, int& k) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Could not open file");
    }

    json data;
    file >> data;
    file.close();

    n = data["keys"]["n"];
    k = data["keys"]["k"];

    map<int, pair<int, string>> input;
    
    for (auto& [key, value] : data.items()) {
        if (key == "keys") continue;
        
        int x = stoi(key);
        int base = value["base"];
        string val = value["value"];
        
        input[x] = {base, val};
    }
    
    return input;
}

int main(int argc, char* argv[]) {
    try {
        string filename = "case.json";
        
        if (argc > 1) {
            filename = argv[1];
        }
        
        int n, k;
        map<int, pair<int, string>> input = readJsonFile(filename, n, k);
        
        vector<pair<long long, long long>> points;
        
        for (auto& entry : input) {
            if ((int)points.size() == k) break;
            
            int x = entry.first;
            int base = entry.second.first;
            string val = entry.second.second;
            
            long long y = convertToDecimal(val, base);
            points.push_back({x, y});
        }
        
        if (points.size() < k) {
            throw runtime_error("Not enough points");
        }
        
        long long secret = findConstantTerm(points);
        
        cout << secret << endl;
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}
