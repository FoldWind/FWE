#include "create_wiki_controller.h"
#include <cctype>
#include <filesystem>
#include <windows.h>
#include <string>
using namespace std;
static wstring utf8ToWide(const string& link)
{
    int length = MultiByteToWideChar(CP_UTF8, 0, link.c_str(), -1, nullptr, 0);
    wstring w(static_cast<size_t>(length - 1), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, link.c_str(), -1, &w[0], length);
    return w;
}
static bool allowedChar(const string& link, size_t counter)
{
    unsigned char character = static_cast<unsigned char>(link[counter]);
    if (isalnum(character) || character == '_' || character == '-' || character == ' ')
    {
        return true;
    }
    if ((character == 0xD0 || character == 0xD1) && counter + 1 < link.size())
    {
        unsigned char next = static_cast<unsigned char>(link[counter + 1]);
        return next >= 0x80 && next <= 0xBF;
    }
    return false;
}
void CreateWikiController::getPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback)
{
    HttpViewData data;
    auto resp = HttpResponse::newHttpViewResponse("Sozdat_viki", data);
    callback(resp);
}
void CreateWikiController::submit(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback)
{
    string wiki_name = req->getParameter("title");
    string wiki_language = req->getParameter("language");
    string safe_wiki_name, safe_wiki_language;
    for (size_t counter = 0; counter < wiki_name.size(); counter++)
    {
        if (allowedChar(wiki_name, counter))
        {
            safe_wiki_name += wiki_name[counter];
            unsigned char character = static_cast<unsigned char>(wiki_name[counter]);
            if (character >= 0x80)
            {
                safe_wiki_name += wiki_name[++counter];
            }
        }
    }
    for (size_t counter = 0; counter < wiki_language.size(); counter++)
    {
        if (allowedChar(wiki_language, counter))
        {
            safe_wiki_language += wiki_language[counter];
            unsigned char character = static_cast<unsigned char>(wiki_language[counter]);
            if (character >= 0x80)
            {
                safe_wiki_language += wiki_language[++counter];
            }
        }
    }
    filesystem::path exe = filesystem::current_path().parent_path() / "utils" / "create_wiki.exe";
    string command = exe.string() + " \"" + safe_wiki_name + "\" " + safe_wiki_language;
    LOG_INFO << "TITLE " << safe_wiki_name << " LANG " << safe_wiki_language;
    LOG_INFO << "CMD " << command;
    _wsystem(utf8ToWide(command).c_str());
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k302Found);
    resp->addHeader("Location", "/tools/ru/Создать вики");
    callback(resp);
}