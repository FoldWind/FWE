#pragma once
#include <drogon/HttpController.h>
using namespace drogon;
class WikiCtrl : public drogon::HttpController<WikiCtrl>
{
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(WikiCtrl::getCreateWikiPage, "/tools/{lang}/{create_wiki_page}", Get);
    ADD_METHOD_TO(WikiCtrl::createWiki, "/tools/{lang}/{create_wiki_page}/submit", Post);
    ADD_METHOD_TO(WikiCtrl::getPage, "/wikies/{lang}/{wiki_name}/{page_name}", Get);
    ADD_METHOD_TO(WikiCtrl::savePage, "/wikies/{lang}/{wiki_name}/{page_name}", Post);
    ADD_METHOD_TO(WikiCtrl::getCreateSpecialPageCreatePage, "/wikies/{lang}/{wiki_name}/{service_page}/{create_page_page}", Get);
    ADD_METHOD_TO(WikiCtrl::createPage, "/wikies/{lang}/{wiki_name}/{service_page}/{create_page_page}/submit", Post);
    METHOD_LIST_END
    void getPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& wiki_name, const std::string& page_name);
    void getCreateWikiPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& create_wiki_page);
    void createWiki(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& create_wiki_page);
    void getCreateSpecialPageCreatePage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& wiki_name, const std::string& service_page, const std::string& create_page_page);
    void createPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& wiki_name, const std::string& service_page, const std::string& create_page_page);
    void savePage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& language, const std::string& wiki_name, const std::string& page_name);
    void renderEditor(const std::function<void(const HttpResponsePtr&)>& callback, const std::string& wiki_language_normalized, const std::string& wiki_name_normalized, const std::string& page_name_normalized, const std::string& content_body);
};