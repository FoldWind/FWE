#include "WikiCtrl.h"
#include <cctype>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <string>
#include <windows.h>
using namespace std;
namespace fs = std::filesystem;
static wstring utf8ToWide(const string& link)
{
    int length = MultiByteToWideChar(CP_UTF8, 0, link.c_str(), -1, nullptr, 0);
    wstring w(static_cast<size_t>(length - 1), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, link.c_str(), -1, &w[0], length);
    return w;
}
static fs::path utf8Path(const string& s)
{
    if (s.empty()) return {};
    return fs::path(utf8ToWide(s));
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
void WikiCtrl::getPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& wiki_name, const std::string& page_name)
{
    fs::path root = fs::current_path();
    if (root.filename() == "build" || root.filename() == "Release")
    {
        root = root.parent_path();
    }
    if (root.filename() == "Release")
    {
        root = root.parent_path().parent_path();
    }
    fs::path wiki_dir = utf8Path("views/wikies/") / utf8Path(lang) / utf8Path(wiki_name);
    fs::path content_file = wiki_dir / (utf8Path(page_name).wstring() + L".html");
    if (!fs::exists(wiki_dir))
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k404NotFound);
        resp->setBody("Вики не найдена.");
        callback(resp);
        return;
    }
    fs::path safe_wiki_dir, safe_content_file;
    try
    {
        safe_wiki_dir = fs::canonical(wiki_dir);
        safe_content_file = fs::canonical(content_file);
    }
    catch (...)
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k403Forbidden);
        resp->setBody("Страница не существует.");
        callback(resp);
        return;
    }
    if (safe_content_file.parent_path() != safe_wiki_dir)
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k403Forbidden);
        resp->setBody("Доступ запрещён.");
        callback(resp);
        return;
    }
    std::string content_body;
    if (fs::exists(safe_content_file))
    {
        std::ifstream file(safe_content_file, std::ios::binary);
        if (file.is_open())
        {
            std::stringstream buffer;
            buffer << file.rdbuf();
            content_body = buffer.str();
        }
        else
        {
            content_body = "<p>Ошибка чтения файла.</p>";
        }
    }
    else
    {
        content_body = "<p>Страница не найдена. Создайте файл <code>" + page_name + ".html</code>.</p>";
    }
    HttpViewData data;
    data.insert("title", page_name);
    data.insert("content", content_body);
    data.insert("lang", lang);
    data.insert("wiki_name", wiki_name);
    auto resp = HttpResponse::newHttpViewResponse("wiki_page_ru", data);
    callback(resp);
}
void WikiCtrl::getCreateWikiPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback)
{
    HttpViewData data;
    auto resp = HttpResponse::newHttpViewResponse("Sozdat_viki", data);
    callback(resp);
}
void WikiCtrl::createWiki(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback)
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
void WikiCtrl::getCreatePagePage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const string& lang, const string& wiki_name)
{
    HttpViewData data;
    data.insert("lang", lang);
    data.insert("wiki_name", wiki_name);
    auto resp = HttpResponse::newHttpViewResponse("Sozdat_stranicy", data);
    callback(resp);
}
void WikiCtrl::createPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const string& lang, const string& wiki_name)
{
    string page_title = req->getParameter("title");
    string safe_page_title;
    for (size_t counter = 0; counter < page_title.size(); counter++)
    {
        if (allowedChar(page_title, counter))
        {
            safe_page_title += page_title[counter];
            unsigned char character = static_cast<unsigned char>(page_title[counter]);
            if (character >= 0x80)
            {
                safe_page_title += page_title[++counter];
            }
        }
    }
    if (safe_page_title.empty())
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k400BadRequest);
        resp->setBody("Укажите корректное название страницы.");
        callback(resp);
        return;
    }
    fs::path wiki_dir = utf8Path("views/wikies/") / utf8Path(lang) / utf8Path(wiki_name);
    if (!fs::exists(wiki_dir))
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k404NotFound);
        resp->setBody("Вики не найдена.");
        callback(resp);
        return;
    }
    fs::path page_file = wiki_dir / (utf8Path(safe_page_title).wstring() + L".html");
    if (!fs::exists(page_file))
    {
        ofstream file(page_file, std::ios::binary);
        file << "<p>Страница \"" << safe_page_title << "\" создана. Наполните её контентом.</p>";
    }
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k302Found);
    resp->addHeader("Location", "/wikies/" + lang + "/" + drogon::utils::urlEncode(wiki_name) + "/" + drogon::utils::urlEncode(safe_page_title));
    callback(resp);
}