#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

struct Article {
    string title;
    int comments;
};

size_t writeCallback(void* contents, size_t size, size_t nmemb, string* output) {
    output->append((char*)contents, size * nmemb);
    return size * nmemb;
}

string fetchPage(const string& url) {
    CURL* curl = curl_easy_init();
    if (!curl) return "";

    string response;
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    CURLcode res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK) return "";
    return response;
}

vector<string> topArticles(int limit) {
    vector<Article> articles;

    string first = fetchPage("https://jsonmock.hackerrank.com/api/articles?page=1");
    if (first.empty()) return {};

    json data = json::parse(first, nullptr, false);
    if (data.is_discarded()) return {};

    int totalPages = data["total_pages"];

    for (int page = 1; page <= totalPages; page++) {
        string raw = fetchPage("https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page));
        if (raw.empty()) continue;

        json pageData = json::parse(raw, nullptr, false);
        if (pageData.is_discarded()) continue;

        for (auto& item : pageData["data"]) {
            string title = "";

            if (!item["title"].is_null())
                title = item["title"];
            else if (!item["story_title"].is_null())
                title = item["story_title"];

            if (title.empty()) continue;

            int comments = item["num_comments"].is_null() ? 0 : item["num_comments"].get<int>();
            articles.push_back({title, comments});
        }
    }

    sort(articles.begin(), articles.end(), [](const Article& a, const Article& b) {
        if (a.comments != b.comments)
            return a.comments > b.comments;
        return a.title < b.title; // alphabetical on tie
    });

    vector<string> result;
    for (int i = 0; i < limit && i < (int)articles.size(); i++)
        result.push_back(articles[i].title);

    return result;
}