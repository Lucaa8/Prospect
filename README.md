# Prospect <!-- omit in toc -->

Also known as "The Cycle: Frontier".

## Table of Contents <!-- omit in toc -->

- [Features](#features)
- [Running locally](#running-locally)
  - [1. Prerequisites](#1-prerequisites)
    - [1.1 How to download Season 2 client from SteamDB using Steam console](#11-how-to-download-season-2-client-from-steamdb-using-steam-console)
  - [2. Unpack `Prospect.Server.Api`](#2-unpack-prospectserverapi)
  - [3. Generate and import SSL certificate](#3-generate-and-import-ssl-certificate)
  - [4. Install LoaderPack](#4-install-loaderpack)
    - [4.1 Install Discord Rich Presence (optional)](#41-install-discord-rich-presence-optional)
  - [5. Run the server](#5-run-the-server)
  - [6. Run the game](#6-run-the-game)
- [Troubleshooting and FAQ](#troubleshooting-and-faq)
  - [How to remove the certificate?](#how-to-remove-the-certificate)
  - [`generate_ssl.exe` is flagged as a virus](#generate_sslexe-is-flagged-as-a-virus)
  - [Can I use the Season 3 client?](#can-i-use-the-season-3-client)
  - [Prospect.Server.Api does not start](#prospectserverapi-does-not-start)
  - [Login Failed. Error code: 3](#login-failed-error-code-3)
  - [Login Failed. Error code: 5](#login-failed-error-code-5)
- [Development](#development)

## Features

* [x] Basic login with Steam
* [x] EULA acceptance
* [x] Tutorial
* [x] Single-player station (Season 2):
  * [x] Onboarding
  * [ ] Matchmaking and deployment
    * [x] Solo
    * [ ] Squad
    * [ ] Items insurance
  * [x] Inventory and loadout
  * [x] Quests
  * [x] Faction progression
  * [ ] Season pass
  * [ ] Aurum Shops
    * [ ] Daily shop
    * [ ] Weekly shop
    * [ ] Shop rotation
  * [x] Daily login
  * [x] Character appearance and emotes
  * [x] Item Shops
  * [x] Crafting station
  * [x] Quarters
  * [x] Player balance
  * [ ] Social features
  * [ ] Proximity voice
    * [x] Vivox login
    * [x] Vivox create and join channel
    * [ ] Proximity voice works
* [x] Game mechanics
  * [x] Can deploy through terminal
  * [x] Can deploy with loadout
  * [x] Can evac
  * [x] Can do quests (except PvP)
  * [x] Can gain/lose loot
  * [x] Can use Alien Forge
* [x] Map content
  * [x] Bright Sands
  * [x] Crescent Falls
  * [x] Tharis Island
* [x] [Discord Rich Presence](DISCORD.md)

## Running locally

> [!NOTE]
> If you've already completed setup, skip to [5. Run the server](#5-run-the-server).

### 1. Prerequisites

> [!IMPORTANT]
> You must have The Cycle: Frontier from Steam in your Steam library to be able to download it.
> Otherwise, the download will fail with an error message about missing license.

Before starting setup, install [MongoDB Community Edition](https://fastdl.mongodb.org/windows/mongodb-windows-x86_64-8.0.4-signed.msi) and download the [Season 2 game client](#11-how-to-download-season-2-client-from-steamdb-using-steam-console) using Steam depot manifest `4623363103423775682`.

Download these archives from the [Season 2 release](https://github.com/Lucaa8/Prospect/releases/tag/V1.0).

- [`Prospect.Server.Api-S2.zip`](https://github.com/Lucaa8/Prospect/releases/download/V1.0/Prospect.Server.Api-S2.zip) for the local server.
- [`LoaderPack.zip`](https://github.com/Lucaa8/Prospect/releases/download/V1.0/LoaderPack.zip) for the game client.
- [`DiscordPresence.zip`](https://github.com/Lucaa8/Prospect/releases/download/V1.0/DiscordPresence.zip) for the optional Discord Rich Presence mod.

#### 1.1 How to download Season 2 client from SteamDB using Steam console

> [!WARNING]
> This will overwrite the existing client if you try to download a different manifest!

1. With Steam running, press `Win+R` and enter `steam://nav/console`. A Steam console will open.

1. Open [The Cycle: Frontier SteamDB manifests](https://steamdb.info/depot/868271/manifests/).

1. Make sure you have **Copy format** set to **Steam console**.

1. Press `CTRL+F` and enter `4623363103423775682` to find the manifest for Season 2 version 2.7.2 client.

1. Click the ![Copy](./_assets/steamdb_copy.PNG) icon to copy the download command.

1. Paste the command in the Steam console and press `Enter`.

1. The depot will begin downloading. You should receive a notification and the destination folder when the download is complete.

### 2. Unpack `Prospect.Server.Api`

Extract `Prospect.Server.Api-S2.zip` to a folder of your choice.

### 3. Generate and import SSL certificate

> [!IMPORTANT]
> Do not share the generated certificate! Generated certificate includes a private key that may be used to generate other certificates and compromise your security.

A connection to the server is served over a secured connection. The server uses self-signed certificate that must be added to trusted authorities in order for the game
to successfully communicate with the local server. Do the following:

1. Open the folder with `Prospect.Server.Api`.

1. Double-click `generate_ssl.exe`. `certificate.pfx` will appear in the same folder.

1. Double-click `certificate.pfx`. The Certificate Import Wizard will open:

    1. Select **Current User** under Store Location and click **Next**.

    1. Leave **File to Import** unchanged and click **Next**.

    1. Leave **Password** empty and click **Next**.

    1. Select **Place all certificates in the following store** > **Browse...**. Choose **Trusted Root Certification Authorities** and click **OK**. Click **Next**.

    1. Click **Finish**. A **Security Warning** popup may appear, make sure it specifies `127.0.0.1` certification authority and click **Yes**.

### 4. Install LoaderPack

1. Extract the contents of `LoaderPack.zip` directly into your game's `Prospect\Binaries\Win64` folder.
2. Check that `Prospect.Client.Loader.exe` and `dwmapi.dll` are directly inside `Win64` and that `UE4SS.dll` is at `Win64\ue4ss\UE4SS.dll`.
3. Create a shortcut to `Prospect.Client.Loader.exe` to launch the game.

#### 4.1 Install Discord Rich Presence (optional)

1. After installing LoaderPack, extract the contents of `DiscordPresence.zip` directly into `Prospect\Binaries\Win64\ue4ss\Mods`.
2. Replace `mods.json` and `mods.txt` with the versions in the archive when prompted.
3. Open the Discord desktop client before launching the game.

See the [Discord Rich Presence guide](DISCORD.md) for screenshots and details.

### 5. Run the server

Make sure MongoDB is running. Open the extracted server folder and run `Prospect.Server.Api.exe`.

> [!IMPORTANT]
> Do not close the console when you run the game.

### 6. Run the game

With the server and Steam running, launch the game using your shortcut to `Prospect.Client.Loader.exe`.

## Troubleshooting and FAQ

### How to remove the certificate?

If you've installed the certificate for the **Current User**:

1. Open **Start** and enter `certmgr.msc`.

1. Expand **Trusted Root Certification Authorities** and select **Certificates**.

1. Find `127.0.0.1`, right-click it > **Delete**.

If you've installed the certificate for the **Local Machine**, repeat the same steps but instead open `certlm.msc`.

### `generate_ssl.exe` is flagged as a virus

`generate_ssl.exe` is a Python application packed with PyInstaller and some anti-viruses may flag it as a virus.
This application is a simple certificate generator and you can find its source code in `utils/generate_ssl.py`.

### Can I use the Season 3 client?

This release targets the Season 2 client. Season 3 has not been tested with these packs.

### Prospect.Server.Api does not start

Make sure you have [.NET Runtime 8.0](https://aka.ms/dotnet-core-applaunch?missing_runtime=true&arch=x64&rid=win-x64&os=win10&apphost_version=8.0.11) and [ASP.NET Core 8.0](https://aka.ms/dotnet-core-applaunch?framework=Microsoft.AspNetCore.App&framework_version=8.0.0&arch=x64&rid=win-x64&os=win10) installed.

### Login Failed. Error code: 3

Make sure Steam is running and launch the game with `Prospect.Client.Loader.exe`. The loader creates `steam_appid.txt` if it is missing. If the file already exists in `Win64`, open it and check that it contains `868270`.

### Login Failed. Error code: 5

Make sure that `Prospect.Server.Api` server is running.

If the server is running, press `Alt+Tab` to a game console that opens when you start the game and check for the following:

* `libcurl error 7 (Couldn't connect to server)` - indicates that the `Prospect.Server.Api` is not running.
  ![](./_assets/connection_refused_error.png)

* `InvalidAPIEndpoint` - indicates that you are running the game using the original shortcut and not using `Prospect.Client.Loader`.
  ![](./_assets/invalid_api_endpoint.PNG)

* `libcurl error 60 (Peer certificate cannot be authenticated with given CA certificates)` - indicates that the certificate was not installed correctly. Check in `certmgr.msc` that the certificate for the local server is in **Trusted Root Certification Authorities**. Try removing the local server certificate and importing it again by following [3. Generate and import SSL certificate](#3-generate-and-import-ssl-certificate).
  ![](./_assets/certificate_error.PNG)

* `HTTP code: 500` - usually indicates that MongoDB is not running. Make sure that MongoDB is installed and and that `MongoDB Server` is running in `services.msc`.
  ![](./_assets/mongodb_error.PNG)

## Development

TBD
