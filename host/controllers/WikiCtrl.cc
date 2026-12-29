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
static string normalizeName(string string_variable)
{
    if (string_variable.find('%') != string::npos)
    {
        string_variable = drogon::utils::urlDecode(string_variable);
    }
    return string_variable;
}
static wstring utf8ToWide(const string& link)
{
    int length = MultiByteToWideChar(CP_UTF8, 0, link.c_str(), -1, nullptr, 0);
    wstring w(static_cast<size_t>(length - 1), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, link.c_str(), -1, &w[0], length);
    return w;
}
static fs::path utf8Path(const string& string_variable)
{
    if (string_variable.empty()) return {};
    return fs::path(utf8ToWide(string_variable));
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
static string urlPart(const string& string_variable)
{
    return drogon::utils::urlEncode(normalizeName(string_variable));
}
static string toDisplay(string string_variable)
{
    return normalizeName(move(string_variable));
}
static string toUrl(const string& string_variable)
{
    return drogon::utils::urlEncode(normalizeName(string_variable));
}
static const map<string, string>& labels()
{
    static const map<string, string> ru = {
        { "nav_create_wiki", "Создать вики" },
        { "nav_create_page", "Создать страницу" },
        { "nav_edit_page", "Редактировать страницу" },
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
        { "add_content", "Данная страница пустая. Вы можете " },
        { "fill_content", "наполнить её контентом" },
        { "wiki", " вики" },
        { "page_exists", "Страница с таким названием уже существует." },
        { "create_page_failed", "Не удалось создать страницу." },
        { "form_save", "Сохранить"},
    };
    return ru;
}
static string translatable(const string& language, const string& key)
{
    (void)language;
    auto iterator = labels().find(key);
    return iterator != labels().end() ? iterator->second : key;
}
static void insertLabels(HttpViewData& data, const string& language)
{
    for (const auto& [key, value] : labels())
    {
        (void)language;
        data.insert(key, value);
        data.insert(key + "_url", toUrl(value));
    }
}
static bool isServicePath(const string& language, const string& segment_1, const string& segment_2)
{
    return toDisplay(segment_1) == translatable(language, "service_page_create_page") && toDisplay(segment_2) == translatable(language, "nav_create_page");
}
static bool isBlank(const string& string_variable)
{
    for (unsigned char character : string_variable)
        if (!isspace(character))
            return false;
    return true;
}
void WikiCtrl::renderEditor(const function<void(const HttpResponsePtr&)>& callback, const string& wiki_language_normalized, const string& wiki_name_normalized, const string& page_name_normalized, const string& content_body)
{
    HttpViewData data;
    insertLabels(data, wiki_language_normalized);
    data.insert("language", wiki_language_normalized);
    data.insert("wiki_url", urlPart(wiki_name_normalized));
    data.insert("title", page_name_normalized);
    data.insert("fwt_content", content_body);
    data.insert("language_url", toUrl(wiki_language_normalized));
    data.insert("page_url", toUrl(page_name_normalized));
    callback(HttpResponse::newHttpViewResponse("edit_page", data));
}
void WikiCtrl::getPage(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& language, const string& wiki_name, const string& page_name)
{
    bool edit_mode = (req->getParameter("action") == "edit");
    string wiki_language_normalized = normalizeName(language);
    string wiki_name_normalized = normalizeName(wiki_name);
    string page_name_normalized = normalizeName(page_name);
    fs::path wiki_directory = utf8Path("views/wikies/") / utf8Path(wiki_language_normalized) / utf8Path(wiki_name_normalized);
    fs::path safe_wiki_dir, safe_content_file;
    fs::path content_file = wiki_directory / (utf8Path(page_name_normalized).wstring() + (edit_mode ? L".fwt" : L".html"));
    string content_body;
    if (!fs::exists(wiki_directory))
    {
        HttpViewData data;
        insertLabels(data, wiki_language_normalized);
        data.insert("language", wiki_language_normalized);
        data.insert("wiki_url", toUrl(wiki_name_normalized));
        data.insert("title", page_name_normalized);
        string href = "/tools/" + toUrl(language) + "/" + toUrl(translatable(language, "nav_create_wiki"));
        string content = "<p>" + translatable(wiki_language_normalized, "create_wiki") + "<a href = \"" + href + "\">" + translatable(wiki_language_normalized, "create_link") + "</a>" + "!" + "</p>";
        data.insert("!content", content);
        callback(HttpResponse::newHttpViewResponse("wiki_page", data));
        return;
    }
    if (!fs::exists(content_file))
    {
        if (edit_mode)
        {
            renderEditor(callback, wiki_language_normalized, wiki_name_normalized, page_name_normalized, "");
            return;
        }
        HttpViewData data;
        insertLabels(data, wiki_language_normalized);
        data.insert("language", wiki_language_normalized);
        data.insert("wiki_url", toUrl(wiki_name_normalized));
        data.insert("title", page_name_normalized);
        string href = "/wikies/" + toUrl(language) + "/" + toUrl(wiki_name_normalized) + "/" + toUrl(translatable(language, "service_page_create_page")) + "/" + toUrl(translatable(language, "nav_create_page"));
        string content = "<p>" + translatable(wiki_language_normalized, "create_page") + "<a href = \"" + href + "\">" + translatable(wiki_language_normalized, "create_link") + "</a>" + "!" + "</p>";
        data.insert("!content", content);
        callback(HttpResponse::newHttpViewResponse("wiki_page", data));
         return;
    }
    try
    {
        safe_wiki_dir = fs::canonical(wiki_directory);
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
    ifstream file(safe_content_file, ios::binary);
    if (file.is_open())
    {
        stringstream buffer;
        buffer << file.rdbuf();
        content_body = buffer.str();
    }
    if(!edit_mode)
    {
        if (isBlank(content_body))
        {
            HttpViewData data;
            insertLabels(data, wiki_language_normalized);
            data.insert("language", wiki_language_normalized);
            data.insert("wiki_url", toUrl(wiki_name_normalized));
            data.insert("title", page_name_normalized);
            string href = "/tools/" + toUrl(language) + "/" + toUrl(translatable(language, "nav_create_wiki"));
            string content = "<p>" + translatable(wiki_language_normalized, "add_content") + "<a href = \"" + href + "\">" + translatable(wiki_language_normalized, "fill_content") + "</a>" + "!" + "</p>";
            data.insert("!content", content);
            callback(HttpResponse::newHttpViewResponse("wiki_page", data));
            return;
        }
    }
    if(edit_mode)
    {
        renderEditor(callback, wiki_language_normalized, wiki_name_normalized, page_name_normalized, content_body);
        return;
    }
    HttpViewData data;
    insertLabels(data, wiki_language_normalized);
    data.insert("language", wiki_language_normalized);
    data.insert("wiki_url", urlPart(wiki_name_normalized));
    data.insert("title", page_name_normalized);
    data.insert("!content", content_body);
    callback(HttpResponse::newHttpViewResponse("wiki_page", data));
}
static auto unknownPath(const string& language)
{
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k404NotFound);
    resp->setBody(translatable(language, "page_not_found"));
    return resp;
}
void WikiCtrl::getCreateWikiPage(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& language, const string& create_wiki_page)
{
    string wiki_language_normalized = normalizeName(language);
    if (normalizeName(create_wiki_page) != translatable(wiki_language_normalized, "nav_create_wiki"))
    {
        callback(unknownPath(wiki_language_normalized));
        return;
    }
    HttpViewData data;
    insertLabels(data, wiki_language_normalized);
    data.insert("language", wiki_language_normalized);
    callback(HttpResponse::newHttpViewResponse("create_wiki", data));
}
void WikiCtrl::createWiki(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& language, const string& create_wiki_page)
{
    string wiki_language_normalized = normalizeName(language);
    if (normalizeName(create_wiki_page) != translatable(wiki_language_normalized, "nav_create_wiki"))
    {
        callback(unknownPath(wiki_language_normalized));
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
    LOG_INFO << "TITLE " << safe_wiki_name << " language " << safe_wiki_language;
    LOG_INFO << "CMD " << command;
    _wsystem(utf8ToWide(command).c_str());
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k302Found);
    string full_wiki_name = safe_wiki_name + translatable(wiki_language_normalized, "wiki");
    resp->addHeader("Location", "/wikies/" + toUrl(wiki_language_normalized) + "/" + toUrl(full_wiki_name) + "/" + toUrl(full_wiki_name));
    callback(resp);
}
void WikiCtrl::savePage(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& language, const string& wiki_name, const string& page_name)
{
    string wiki_language_normalized = normalizeName(language);
    string wiki_name_normalized = normalizeName(wiki_name);
    string page_name_normalized = normalizeName(page_name);
    fs::path wiki_directory = utf8Path("views/wikies/") / utf8Path(wiki_language_normalized) / utf8Path(wiki_name_normalized);
    if (!fs::exists(wiki_directory))
    {
        HttpViewData data;
        insertLabels(data, wiki_language_normalized);
        data.insert("language", wiki_language_normalized);
        data.insert("wiki_url", toUrl(wiki_name_normalized));
        string href = "/tools/" + toUrl(language) + "/" + toUrl(translatable(language, "nav_create_wiki"));
        string content = "<p>" + translatable(wiki_language_normalized, "create_wiki") + "<a href = \"" + href + "\">" + translatable(wiki_language_normalized, "create_link") + "</a>" + "!" + "</p>";
        data.insert("!content", content);
        callback(HttpResponse::newHttpViewResponse("wiki_page", data));
        return;
    }
    string content = req->getParameter("content");
    fs::path fwt_file = wiki_directory / (utf8Path(page_name_normalized).wstring() + L".fwt");
    fs::path safe_wiki_dir, safe_fwt;
    try
    {
        safe_wiki_dir = fs::canonical(wiki_directory);
        safe_fwt = fs::canonical(fwt_file);
    }
    catch (...)
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k400BadRequest);
        callback(resp);
        return;
    }
    if (safe_fwt.parent_path() != safe_wiki_dir)
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k403Forbidden);
        resp->setBody("Доступ запрещён.");
        callback(resp);
        return;
    }
    ofstream fwt(safe_fwt, ios::binary);
    if (!fwt.is_open())
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k500InternalServerError);
        resp->setBody(translatable(wiki_language_normalized, "create_page_failed"));
        callback(resp);
        return;
    }
    fwt << content;
    fwt.close();
    fs::path exe = fs::current_path().parent_path() / "utils" / "edit_page.exe";
    string command = exe.string() + " \"" + wiki_name_normalized + "\" \"" + wiki_language_normalized + "\" \"" + page_name_normalized + "\"";
    LOG_INFO << "WIKI " << wiki_name_normalized << " language " << wiki_language_normalized << " PAGE " << page_name_normalized;
    LOG_INFO << "CMD " << command;
    int return_value = _wsystem(utf8ToWide(command).c_str());
    if (return_value != 0)
    {
        LOG_ERROR << "convert_fwt failed, code " << return_value;
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k500InternalServerError);
        resp->setBody(translatable(wiki_language_normalized, "create_page_failed"));
        callback(resp);
        return;
    }
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k302Found);
    resp->addHeader("Location", "/wikies/" + toUrl(wiki_language_normalized) + "/" + toUrl(wiki_name_normalized) + "/" + toUrl(page_name_normalized));
    callback(resp);
}
void WikiCtrl::getCreateSpecialPageCreatePage(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& language, const string& wiki_name, const string& service_page, const string& create_page_page)
{
    string wiki_language_normalized = normalizeName(language);
    if (!isServicePath(language, service_page, create_page_page))
    {
        callback(unknownPath(wiki_language_normalized));
        return;
    }
    HttpViewData data;
    insertLabels(data, wiki_language_normalized);
    data.insert("language", wiki_language_normalized);
    data.insert("wiki_url", urlPart(normalizeName(wiki_name)));
    callback(HttpResponse::newHttpViewResponse("create_page", data));
}
void WikiCtrl::createPage(const HttpRequestPtr& req, function<void(const HttpResponsePtr&)>&& callback, const string& language, const string& wiki_name, const string& service_page, const string& create_page_page)
{
    string wiki_language_normalized = normalizeName(language);
    string wiki_name_normalized = normalizeName(wiki_name);
    if (!isServicePath(language, service_page, create_page_page))
    {
        callback(unknownPath(wiki_language_normalized));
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
        resp->setBody(translatable(wiki_language_normalized, "invalid_title"));
        callback(resp);
        return;
    }
    fs::path wiki_directory = utf8Path("views/wikies/") / utf8Path(wiki_language_normalized) / utf8Path(wiki_name_normalized);
    if (!fs::exists(wiki_directory))
    {
        HttpViewData data;
        insertLabels(data, wiki_language_normalized);
        data.insert("language", wiki_language_normalized);
        data.insert("wiki_url", toUrl(wiki_name_normalized));
        string href = "/tools/" + toUrl(language) + "/" + toUrl(translatable(language, "nav_create_wiki"));
        string content = "<p>" + translatable(wiki_language_normalized, "create_wiki") + "<a href = \"" + href + "\">" + translatable(wiki_language_normalized, "create_link") + "</a>" + "!" + "</p>";
        data.insert("!content", content);
        callback(HttpResponse::newHttpViewResponse("wiki_page", data));
        return;
    }
    fs::path page_file = wiki_directory / utf8Path(safe_page_title + ".html");
    if (fs::exists(page_file))
    {
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k400BadRequest);
        resp->setBody(translatable(wiki_language_normalized, "page_exists"));
        callback(resp);
        return;
    }
    fs::path exe = fs::current_path().parent_path() / "utils" / "create_page.exe";
    string command = exe.string() + " \"" + wiki_name_normalized + "\" \"" + wiki_language_normalized + "\" \"" + safe_page_title + "\"";
    LOG_INFO << "WIKI " << wiki_name_normalized << " language " << wiki_language_normalized << " PAGE " << safe_page_title;
    LOG_INFO << "CMD " << command;
    int return_value = _wsystem(utf8ToWide(command).c_str());
    if (return_value != 0)
    {
        LOG_ERROR << "create_page.exe failed, code " << return_value;
        auto resp = HttpResponse::newHttpResponse();
        resp->setStatusCode(k500InternalServerError);
        resp->setBody(translatable(wiki_language_normalized, "create_page_failed"));
        callback(resp);
        return;
    }
    auto resp = HttpResponse::newHttpResponse();
    resp->setStatusCode(k302Found);
    resp->addHeader("Location", "/wikies/" + toUrl(wiki_language_normalized) + "/" + toUrl(wiki_name_normalized) + "/" + toUrl(safe_page_title));
    callback(resp);
}