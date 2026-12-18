# ATM Desktop App

Qt 6/C++ desktop client for an ATM Web API. Account and transaction data are
handled by the API; the desktop app does not use its former local JSON store.

## Build and run

Install CMake, a C++17 compiler, and Qt 6 with the Widgets and Network modules.
Then build from the repository root:

```sh
cmake -S . -B build-local
cmake --build build-local
```

Set the API's base URL when launching the desktop application. The default is
`http://localhost:5000/api`.

```sh
ATM_API_BASE_URL=http://localhost:5000/api ./build-local/ATM_Desktop_App
```

For a local CMake build, edit `build-local/atm.ini`. The environment variable
`ATM_API_BASE_URL` overrides this setting. The value is the API prefix, not an
individual endpoint; the app does not load `.env` files.

## Windows desktop installer

The **Windows desktop build** workflow runs on pushes and can also be started
manually from the repository's Actions tab. Download the
`ATM_Desktop_App-windows-x64` artifact from a successful run. Run
`ATM_Desktop_App-Setup-x64.exe` to install the app and add a Start Menu
shortcut; the installer can also add a desktop shortcut. The portable ZIP is
available in the same artifact if you prefer not to install it. A C++ compiler
and Qt are not needed on the Windows machine.

The installed app reads `atm.ini` beside `ATM_Desktop_App.exe`. Set its API
base URL to the computer running your ATM API; the default
`http://localhost:5000/api` works only when the API runs on the same computer.
`ATM_API_BASE_URL` overrides the configuration file.

This repository contains the desktop client, not the ATM API server. Installing
the app provides a normal Windows desktop program, but account creation, login,
and ATM operations require the separately running API described below.

## API contract

All routes below are appended to the base URL. JSON responses must be objects
with a boolean `success` and optional `message`. Failed requests may also use
ASP.NET Problem Details fields such as `detail` or `title`.

| Method | Route | Request / response fields |
| --- | --- | --- |
| `POST` | `/atm/register` | Request: `name`, `email`, `pin`, `initialDeposit`. Success response: `cardNumber`. |
| `POST` | `/atm/login` | Request: `cardNumber`, `pin`. Success response: `accessToken`, `cardNumber`, `name`. |
| `GET` | `/atm/balance?card=...` | Success response: numeric `balance`. |
| `POST` | `/atm/deposit` | Request: `cardNumber`, `amount`. |
| `POST` | `/atm/withdraw` | Request: `cardNumber`, `amount`. |
| `POST` | `/atm/transfer` | Request: `fromCard`, `toCard`, `amount`, `pin`. |
| `POST` | `/atm/change-pin` | Request: `cardNumber`, `oldPin`, `newPin`. |
| `GET` | `/atm/statement?card=...` | Success response: `transactions`, an array of `{ type, amount, date, note }`; oldest first. |

Example successful login response:

```json
{
  "success": true,
  "message": "Login successful",
  "accessToken": "<JWT>",
  "cardNumber": "4123456789012345",
  "name": "Example Customer"
}
```

After login, the client sends `Authorization: Bearer <accessToken>` on balance,
transaction, and statement requests. Protect those endpoints with JWT
authentication and authorize card/account ownership on the server; do not treat
a supplied card number as proof of identity. The client uses asynchronous HTTP
requests and displays API/network errors in the UI. Run the ASP.NET API
separately and make sure its route and JSON contract match this document.
