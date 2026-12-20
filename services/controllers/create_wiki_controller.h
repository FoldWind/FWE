#pragma once
#include <drogon/HttpController.h>
using namespace drogon;
class CreateWikiController : public drogon::HttpController<CreateWikiController>
{
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(CreateWikiController::getPage, "/ru/create_wiki", Get);
    ADD_METHOD_TO(CreateWikiController::submit,  "/ru/create_wiki/submit", Post);
    METHOD_LIST_END
    void getPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
    void submit(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback);
};