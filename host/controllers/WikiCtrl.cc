#include "WikiCtrl.h"
#include <string>
static std::string transliterate(const std::string& in)
{
    static const std::pair<std::string, std::string> table[] = {
        {"А","A"},{"Б","B"},{"В","V"},{"Г","G"},{"Д","D"},{"Е","E"},{"Ё","Yo"},
        {"Ж","Zh"},{"З","Z"},{"И","I"},{"Й","I"},{"К","K"},{"Л","L"},{"М","M"},
        {"Н","N"},{"О","O"},{"П","P"},{"Р","R"},{"С","S"},{"Т","T"},{"У","U"},
        {"Ф","F"},{"Х","H"},{"Ц","Ts"},{"Ч","Ch"},{"Ш","Sh"},{"Щ","Sch"},{"Ъ",""},
        {"Ы","Y"},{"Ь",""},{"Э","E"},{"Ю","Yu"},{"Я","Ya"},
        {"а","a"},{"б","b"},{"в","v"},{"г","g"},{"д","d"},{"е","e"},{"ё","yo"},
        {"ж","zh"},{"з","z"},{"и","i"},{"й","i"},{"к","k"},{"л","l"},{"м","m"},
        {"н","n"},{"о","o"},{"п","p"},{"р","r"},{"с","s"},{"т","t"},{"у","u"},
        {"ф","f"},{"х","h"},{"ц","ts"},{"ч","ch"},{"ш","sh"},{"щ","sch"},{"ъ",""},
        {"ы","y"},{"ь",""},{"э","e"},{"ю","yu"},{"я","ya"},
    };
    std::string out;
    for (size_t i = 0; i < in.size();)
    {
        bool matched = false;
        for (auto& [cyr, lat] : table)
        {
            if (in.compare(i, cyr.size(), cyr) == 0)
            {
                out += lat;
                i += cyr.size();
                matched = true;
                break;
            }
        }
        if (!matched)
        {
            unsigned char ch = in[i];
            if (std::isalnum(ch) || ch == '_') out += static_cast<char>(ch);
            else out += '_';
            i++;
        }
    }
    std::string collapsed;
    for (size_t i = 0; i < out.size(); i++)
        if (!(out[i] == '_' && i > 0 && out[i - 1] == '_')) collapsed += out[i];
    if (!collapsed.empty() && collapsed[0] == '_') collapsed.erase(0, 1);
    if (!collapsed.empty() && std::isdigit(collapsed[0])) collapsed = "v" + collapsed;
    return collapsed;
}
void WikiCtrl::getPage(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, const std::string& lang, const std::string& page)
{
    HttpViewData data;
    data.insert("title", page);
    auto resp = HttpResponse::newHttpViewResponse(transliterate(page), data);
    callback(resp);
}