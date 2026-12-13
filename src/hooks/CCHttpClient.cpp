#include <Geode/modify/CCHttpClient.hpp>
#include "../ServerAPI.hpp"

using namespace geode::prelude;

class $modify(CCHttpClient) {
	void send(CCHttpRequest* req)
    {
        std::string url = req->getUrl();
        const std::string baseUrl = ServerAPI::get()->getBaseUrl();
        const std::string secondaryUrl = ServerAPI::get()->getSecondaryUrl();
        auto newUrl = ServerAPI::get()->getCurrentURL();

        if (newUrl == "NONE_REGISTERED" || newUrl.empty()) {
            return CCHttpClient::send(req);
        }
        if (url.starts_with("https://www.newgrounds.com/audio/download/")
            && !Mod::get()->getSettingValue<bool>("audio-fix")
        ) {
            req->setUrl(url.replace(0, 41, fmt::format("{}/music/", newUrl)).c_str());
            return CCHttpClient::send(req);
        }

        // Try the full prefixes first (with trailing slash), then the same
        // prefixes without it, so a built-in URL is rewritten either way.
        const std::string prefixes[] = {
            baseUrl,
            secondaryUrl,
            (!baseUrl.empty() && baseUrl.back() == '/') ? baseUrl.substr(0, baseUrl.size() - 1) : std::string(),
            (!secondaryUrl.empty() && secondaryUrl.back() == '/') ? secondaryUrl.substr(0, secondaryUrl.size() - 1) : std::string(),
        };
        for (const auto& prefix : prefixes) {
            if (prefix.empty()) continue;
            if (!url.starts_with(prefix)) continue;
            auto remainder = url.substr(prefix.size());
            std::string replacement = newUrl;
            // Avoid a double slash when the matched prefix had no trailing
            // slash but the remainder starts with one.
            if (!prefix.ends_with("/") && replacement.ends_with("/") && remainder.starts_with("/")) {
                replacement.pop_back();
            }
            auto rewritten = replacement + remainder;
            log::debug("[server-api] Rewriting request URL: {} -> {}", url, rewritten);
            req->setUrl(rewritten.c_str());
            break;
        }

        if (url.find("boomlings.com") != std::string::npos && !url.starts_with(baseUrl) && !url.starts_with(secondaryUrl)) {
            log::warn("[server-api] Built-in server URL did not match known prefixes (base={}, secondary={}): {}", baseUrl, secondaryUrl, url);
        }
        CCHttpClient::send(req);
    }
};
