#include "httplib.h"
#include <iostream>
#include <stack>
#include <vector>
#include <mutex>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

// The stack holding the watch history
stack<string> watchHistory;
mutex historyMutex;

// Helper to escape JSON strings
string escapeJSON(const string& s) {
    ostringstream o;
    for (auto c = s.cbegin(); c != s.cend(); c++) {
        if (*c == '"' || *c == '\\' || ('\x00' <= *c && *c <= '\x1f')) {
            o << "\\u"
              << hex << setw(4) << setfill('0') << static_cast<int>(*c);
        } else {
            o << *c;
        }
    }
    return o.str();
}

int main() {
    httplib::Server svr;

    // POST /api/watch - push to stack
    svr.Post("/api/watch", [](const httplib::Request& req, httplib::Response& res) {
        if (!req.body.empty()) {
            lock_guard<mutex> lock(historyMutex);
            watchHistory.push(req.body);
            res.set_content("{\"status\": \"success\"}", "application/json");
        } else {
            res.status = 400; // Bad request
            res.set_content("{\"status\": \"error\", \"message\": \"Empty body\"}", "application/json");
        }
    });

    // POST /api/undo - pop from stack
    svr.Post("/api/undo", [](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(historyMutex);
        if (!watchHistory.empty()) {
            string popped = watchHistory.top();
            watchHistory.pop();
            string jsonResp = "{\"status\": \"success\", \"removed\": \"" + escapeJSON(popped) + "\"}";
            res.set_content(jsonResp, "application/json");
        } else {
            res.status = 400;
            res.set_content("{\"status\": \"error\", \"message\": \"History is empty\"}", "application/json");
        }
    });

    // GET /api/history - read current stack items
    svr.Get("/api/history", [](const httplib::Request& req, httplib::Response& res) {
        lock_guard<mutex> lock(historyMutex);
        
        // C++ std::stack does not allow iteration. We must copy it to read it.
        stack<string> temp = watchHistory;
        vector<string> items;
        
        while (!temp.empty()) {
            items.push_back(temp.top());
            temp.pop();
        }

        string json = "[";
        for (size_t i = 0; i < items.size(); ++i) {
            json += "\"" + escapeJSON(items[i]) + "\"";
            if (i < items.size() - 1) {
                json += ", ";
            }
        }
        json += "]";

        res.set_content(json, "application/json");
    });

    // Serve static files
    auto ret = svr.set_mount_point("/", "./public");
    if (!ret) {
        cout << "The specified base directory './public' doesn't exist. Creating..." << endl;
        // system is used here purely as fallback if directory does not exist initially
        system("mkdir -p ./public");
        svr.set_mount_point("/", "./public");
    }

    int port = 8080;
    cout << "Server starting at http://localhost:" << port << endl;
    
    // Listen on localhost only
    svr.listen("127.0.0.1", port);

    return 0;
}
