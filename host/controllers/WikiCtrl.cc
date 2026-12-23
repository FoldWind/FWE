#include "WikiCtrl.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <windows.h>
namespace fs = std::filesystem;
static fs::path utf8Path(const std::string& s)
{
    if (s.empty()) return {};
    int len = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(len, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], len);
    return fs::path(w);
}
void WikiCtrl::getPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& wiki_name, const std::string& page_name)
{
    fs::path root = fs::current_path();
    if (root.filename() == "build" || root.filename() == "Release") {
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
    data.insert("title", wiki_name + " — " + page_name);
    data.insert("content", content_body);
    auto resp = HttpResponse::newHttpViewResponse("wiki_page_ru", data);
    callback(resp);
}