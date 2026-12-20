#include "create_wiki_controller.h"
#include <cctype>
#include <filesystem>
using namespace std;
void CreateWikiController::getPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback)
{
    HttpViewData data;
    auto resp = HttpResponse::newHttpViewResponse("main_page", data);
    callback(resp);
}
void CreateWikiController::submit(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback)
{
    string title = req->getParameter("title");
    string language = req->getParameter("language");
    string safeTitle, safeLang;
    for (char ch : title) {
        if (isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-') {
            safeTitle += ch;
        }
    }
    for (char ch : language) {
        if (isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-') {
            safeLang += ch;
        }
    }
    filesystem::path exe = filesystem::current_path().parent_path() / "utils" / "create_wiki.exe";
    string command = exe.string() + " \"" + safeTitle + "\" " + safeLang;
    LOG_INFO << "TITLE: " << safeTitle << " LANG: " << safeLang;
    LOG_INFO << "CMD: " << command;
    system(command.c_str());
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k302Found);
    resp->addHeader("Location", "/ru/create_wiki");
    callback(resp);
}