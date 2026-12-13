# Server API 2.2091 (Beta Port)

> **Beta port for Geometry Dash 2.2091 on Android and Windows.**
> Community port of the original Server API mod, updated for GD 2.2091 and Geode 6.1.0 with universal Android and Windows support. Expect rough edges. Back up your save data before using a beta build.

Server API is the mod that actually switches where Geometry Dash sends its online requests. Other mods (such as GDPS Switcher) register a private server URL with Server API, and Server API rewrites game requests from the built-in Boomlings servers to that server. It also provides the `ServerAPIEvents` API used by those mods.

Version: **v4.1.1** (`km7dev.server_api`)

## Requirements

- Geometry Dash **2.2091**
- Geode **6.1.0**
- Android **ARM32 or ARM64**, or **Windows x64**: the `.geode` in `finished-mod/` is one universal build containing `android32.so`, `android64.so`, and the Windows `.dll`, and the loader picks the right binary for your platform

## Installation

1. Download `km7dev.server_api.geode` from `finished-mod/` in this repo or from the Releases page and install it.
2. If you use GDPS Switcher, install it afterwards from its own repo: https://github.com/hutchingd/GDPS-Switcher-2.2091

## Usage (for mod developers)

Mods register servers through the event exports in `include/ServerAPIEvents.hpp`:

- `registerServer(url, priority, sender)` registers a server URL. The highest-priority registered server becomes the current one.
- `updateServer(...)` changes the URL or priority of an existing registration.
- `removeServer(id, sender)` removes a registration.
- `getCurrentServer()`, `getBaseUrl()`, `getSecondaryUrl()`, and `getRegisteredServers()` expose the current state.

Game requests made through `CCHttpClient` to the built-in Boomlings base URLs are rewritten to the current server URL. Geode `web::WebRequest`s are rewritten only when they carry the cookie `__SERVERAPI_OVERRIDE_URL=1`.

## Fixes in this beta

- The web-request interceptor no longer rewrites URLs to the `NONE_REGISTERED` sentinel when no server is registered.
- Built-in URLs now match with or without a trailing slash, and the secondary (http) prefix uses its real length instead of a hardcoded value.
- Request rewrites are logged (`[server-api] Rewriting request URL: ...`), unmatched built-in URLs warn with the known prefixes, and registration results are logged in `evaluateCache`. If switching still fails, those log lines show which server is current and whether a request was rewritten.
- Built-in base URLs are hardcoded (`https://www.boomlings.com/database/` and `http://www.boomlings.com/database/`) to avoid brittle per-binary offsets for 2.2091.

## Building from source

Requires the Geode CLI and SDK 6.1.0 and the Android NDK.

```sh
geode build -p android32 --config Minisizerel
geode build -p android64 --config Minisizerel
geode build -p windows --config Minisizerel

# Merge all platform builds into one universal .geode
geode package merge <android32.geode> <android64.geode> <windows.geode>
```

The sources in this repo are the exact ones used to build the `.geode` file in `finished-mod/`.

## Credits

- **Original authors:** Alphii and km7dev (Server API).
- **2.2091 porting work:** community port contributors (ElDonan03's 2.2091 offset port, and the hardcoded built-in URL approach), plus the interceptor and logging fixes in this beta.
- **RGDPS Dev Team**: testing, feedback, and porting support.
- **RGDPS Community**: everyone who reported issues and helped test server switching on Android.
- GDPS Switcher (the main mod using this API): https://github.com/hutchingd/GDPS-Switcher-2.2091
- Geode SDK and bindings maintainers.

This is an unofficial community beta port, not affiliated with RobTop Games.

## License

Eclipse Public License 2.0. See `LICENSE`.

## Disclaimer

Beta software: things may break, saves may be lost, and servers may change. Use at your own risk and keep backups of your GD saves. Private servers are third-party services with their own rules. Connecting to one is at your own discretion.
