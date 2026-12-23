#pragma once
#include <drogon/HttpController.h>
using namespace drogon;
class WikiCtrl : public drogon::HttpController<WikiCtrl>
{
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(WikiCtrl::getPage, "/wikies/{lang}/{wiki_name}/{page_name}", Get);
    METHOD_LIST_END
    void getPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& wiki_name, const std::string& page_name);
};