#include "WikiCtrl.h"
#include <cctype>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <string>
#include <map>
#include <windows.h>
using namespace std;
namespace fs = filesystem;
static string normalizeName(string s)
{
    if (s.find('%') != string::npos)
    {
        s = drogon::utils::urlDecode(s);
    }
    return s;
}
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
static string urlPart(const string& s)
{
    return drogon::utils::urlEncode(normalizeName(s));
}
static string toDisplay(string s)
{
    return normalizeName(move(s));
}
static string toUrl(const string& s)
{
    return drogon::utils::urlEncode(normalizeName(s));
}
static const map<string, string>& labels()
{
    static const map<string, string> ru = {
        { "nav_create_wiki", "Создать вики" },
        { "nav_create_page", "Создать страницу" },
        { "page_not_found", "Страница не найдена." },
        { "wiki_not_found", "Вики не найдена." },
        { "page_title", "Название страницы" },
        { "form_create", "Создать" },
        { "form_wiki_title", "Название вики" },
        { "form_language", "Язык вики" },
        { "service_page_create_page", "Служебная" },
        { "invalid_title", "Укажите корректное название страницы." },
        { "create_page", "Данная страница не существует. Вы можете " },
        { "create_wiki", "Данная вики не существует. Вы можете " },
        { "create_link", "создать её" },
        { "add_content", "Данная страница пустая." },
        { "wiki", " вики" },
    };
    return ru;
}
static string tr(const string& lang, const string& key)
{
    (void)lang;
    auto it = labels().find(key);
    return it != labels().end() ? it->second : key;
}
static void insertLabels(HttpViewData& data, const string& lang)
{
    for (const auto& [key, value] : labels())
    {
        (void)lang;
        data.insert(key, value);
        data.insert(key + "_url", toUrl(value));
    }
}
static bool isServicePath(const string& lang, const string& seg1, const string& seg2)
{
    return toDisplay(seg1) == tr(lang, "service_page_create_page") && toDisplay(seg2) == tr(lang, "nav_create_page");
}
static bool isBlank(const string& s)
{
    for (unsigned char c : s)
        if (!isspace(c))
            return false;
    return true;
}
void WikiCtrl::getPage(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& lang, const string& wiki_name, const string& page_name)
{
    string lang_n = normalizeName(lang);
    string wiki_n = normalizeName(wiki_name);
    string page_n = normalizeName(page_name);
    fs::path wiki_dir = utf8Path("views/wikies/") / utf8Path(lang_n) / utf8Path(wiki_n);
    fs::path content_file = wiki_dir / (utf8Path(page_n).wstring() + L".html");
    if (!fs::exists(wiki_dir))
    {
        HttpViewData data;
        insertLabels(data, lang_n);
        data.insert("lang", lang_n);
        data.insert("wiki_url", toUrl(wiki_n));
        data.insert("title", page_n);
        string href = "/tools/" + toUrl(lang) + "/" + toUrl(tr(lang, "nav_create_wiki"));
        string content = "<p>" + tr(lang_n, "create_wiki") + "<a href = \"" + href + "\">" + tr(lang_n, "create_link") + "</a>" + "!" + "</p>";
        data.insert("!content", content);
        callback(HttpResponse::newHttpViewResponse("wiki_page", data));
        return;
    }
    if (!fs::exists(content_file))
    {
        HttpViewData data;
        insertLabels(data, lang_n);
        data.insert("lang", lang_n);
        data.insert("wiki_url", toUrl(wiki_n));
        data.insert("title", page_n);
        string href = "/wikies/" + toUrl(lang) + "/" + toUrl(wiki_n) + "/" + toUrl(tr(lang, "service_page_create_page")) + "/" + toUrl(tr(lang, "nav_create_page"));
        string content = "<p>" + tr(lang_n, "create_page") + "<a href = \"" + href + "\">" + tr(lang_n, "create_link") + "</a>" + "!" + "</p>";
        data.insert("!content", content);
        callback(HttpResponse::newHttpViewResponse("wiki_page", data));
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
        resp->setStatusCode(k400BadRequest);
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
    string content_body;
    ifstream file(safe_content_file, ios::binary);
    if (file.is_open())
    {
        stringstream buffer;
        buffer << file.rdbuf();
        content_body = buffer.str();
    }
    if (isBlank(content_body))
    {
        HttpViewData data;
        insertLabels(data, lang_n);
        data.insert("lang", lang_n);
        data.insert("wiki_url", toUrl(wiki_n));
        data.insert("title", page_n);
        string content = "<p>" + tr(lang_n, "add_content") + "</p>";
        data.insert("!content", content);
        callback(HttpResponse::newHttpViewResponse("wiki_page", data));
        return;
    }
    HttpViewData data;
    insertLabels(data, lang_n);
    data.insert("lang", lang_n);
    data.insert("wiki_url", urlPart(wiki_n));
    data.insert("title", page_n);
    data.insert("!content", content_body);
    callback(HttpResponse::newHttpViewResponse("wiki_page", data));
}
static auto unknownPath(const string& lang)
{
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k404NotFound);
    resp->setBody(tr(lang, "page_not_found"));
    return resp;
}
void WikiCtrl::getCreateWikiPage(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& lang, const string& create_wiki_page)
{
    string lang_n = normalizeName(lang);
    if (normalizeName(create_wiki_page) != tr(lang_n, "nav_create_wiki"))
    {
        callback(unknownPath(lang_n));
        return;
    }
    HttpViewData data;
    insertLabels(data, lang_n);
    data.insert("lang", lang_n);
    callback(HttpResponse::newHttpViewResponse("create_wiki", data));
}
void WikiCtrl::createWiki(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& lang, const string& create_wiki_page)
{
    string lang_n = normalizeName(lang);
    if (normalizeName(create_wiki_page) != tr(lang_n, "nav_create_wiki"))
    {
        callback(unknownPath(lang_n));
        return;
    }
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
    string full_wiki_name = safe_wiki_name + tr(lang_n, "wiki");
    resp->addHeader("Location", "/wikies/" + toUrl(lang_n) + "/" + toUrl(full_wiki_name) + "/" + toUrl(full_wiki_name));
    callback(resp);
}
void WikiCtrl::getCreateSpecialPageCreatePage(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& lang, const string& wiki_name, const string& service_page, const string& create_page_page)
{
    string lang_n = normalizeName(lang);
    if (!isServicePath(lang, service_page, create_page_page))
    {
        callback(unknownPath(lang_n));
        return;
    }
    HttpViewData data;
    insertLabels(data, lang_n);
    data.insert("lang", lang_n);
    data.insert("wiki_url", urlPart(normalizeName(wiki_name)));
    callback(HttpResponse::newHttpViewResponse("create_page", data));
}
void WikiCtrl::createPage(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& lang, const string& wiki_name, const string& service_page, const string& create_page_page)
{
    string lang_n = normalizeName(lang);
    string wiki_n = normalizeName(wiki_name);
    if (!isServicePath(lang, service_page, create_page_page))
    {
        callback(unknownPath(lang_n));
        return;
    }
    string page_title = req->getParameter("title");
    string safe_page_title;
    for (size_t counter = 0; counter < page_title.size(); counter++)
    {
        if (allowedChar(page_title, counter))
        {
            safe_page_title += page_title[counter];
            unsigned char character = static_cast<unsigned char>(page_title[counter]);
            if (character >= 0x80 && counter + 1 < page_title.size())
            {
                safe_page_title += page_title[++counter];
            }
        }
    }
    if (safe_page_title.empty())
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k400BadRequest);
        resp->setBody(tr(lang_n, "invalid_title"));
        callback(resp);
        return;
    }
    fs::path wiki_dir = utf8Path("views/wikies/") / utf8Path(lang_n) / utf8Path(wiki_n);
    if (!fs::exists(wiki_dir))
    {
        HttpViewData data;
        insertLabels(data, lang_n);
        data.insert("lang", lang_n);
        data.insert("wiki_url", toUrl(wiki_n));
        string href = "/tools/" + toUrl(lang) + "/" + toUrl(tr(lang, "nav_create_wiki"));
        string content = "<p>" + tr(lang_n, "create_wiki") + "<a href = \"" + href + "\">" + tr(lang_n, "create_link") + "</a>" + "!" + "</p>";
        data.insert("!content", content);
        callback(HttpResponse::newHttpViewResponse("wiki_page", data));
        return;
    }
    fs::path page_file = wiki_dir / utf8Path(safe_page_title + ".html");
    if (fs::exists(page_file))
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k400BadRequest);
        resp->setBody(tr(lang_n, "page_exists"));
        callback(resp);
        return;
    }
    fs::path exe = fs::current_path().parent_path() / "utils" / "create_page.exe";
    string command = exe.string() + " \"" + wiki_n + "\" \"" + lang_n + "\" \"" + safe_page_title + "\"";
    LOG_INFO << "WIKI " << wiki_n << " LANG " << lang_n << " PAGE " << safe_page_title;
    LOG_INFO << "CMD " << command;
    int ret = _wsystem(utf8ToWide(command).c_str());
    if (ret != 0)
    {
        LOG_ERROR << "create_page.exe failed, code " << ret;
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k500InternalServerError);
        resp->setBody(tr(lang_n, "create_page_failed"));
        callback(resp);
        return;
    }
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k302Found);
    resp->addHeader("Location", "/wikies/" + toUrl(lang_n) + "/" + toUrl(wiki_n) + "/" + toUrl(safe_page_title));
    callback(resp);
}