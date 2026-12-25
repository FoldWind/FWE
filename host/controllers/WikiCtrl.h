#pragma once
#include <drogon/HttpController.h>
using namespace drogon;
class WikiCtrl : public drogon::HttpController<WikiCtrl>
{
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(WikiCtrl::getCreateWikiPage, "/tools/ru/Создать вики", Get);
    ADD_METHOD_TO(WikiCtrl::createWiki, "/tools/ru/Создать вики/submit", Post);
    ADD_METHOD_TO(WikiCtrl::getCreatePagePage, "/wikies/{lang}/{wiki_name}/Служебная: создать страницу", Get);
    ADD_METHOD_TO(WikiCtrl::getPage, "/wikies/{lang}/{wiki_name}/{page_name}", Get);
    ADD_METHOD_TO(WikiCtrl::createPage, "/wikies/{lang}/{wiki_name}/submit", Post);
    METHOD_LIST_END
    void getPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& wiki_name, const std::string& page_name);
    void getCreateWikiPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
    void createWiki(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
    void getCreatePagePage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& wiki_name);
    void createPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& wiki_name);
};