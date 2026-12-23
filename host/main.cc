#include <drogon/drogon.h>
#include "controllers/create_wiki_controller.h"
using namespace drogon;
int main() {
    drogon::app().addListener("0.0.0.0", 8080);
    drogon::app().registerHandler(
        "/ping",
        [](const HttpRequestPtr& req,
           std::function<void(const HttpResponsePtr&)>&& cb)
           {
            auto resp = HttpResponse::newHttpResponse();
            resp->setBody("pong");
            cb(resp);
        },
        {Get});
    for (const auto& h : drogon::app().getHandlersInfo())
    {
        LOG_INFO << "handler: " << std::get<0>(h) << " path: " << std::get<2>(h);
    }
    drogon::app().run();
    return 0;
}