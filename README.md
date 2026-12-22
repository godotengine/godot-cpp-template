# godot-cpp template
This repository serves as a quickstart template for GDExtension development with Godot 4.0+.

## Contents
* Preconfigured source files for C++ development of the GDExtension ([src/](extension/))
* An empty Godot project in [project/](game), to test the GDExtension
* godot-cpp as a submodule (`godot-cpp/`)
* GitHub Issues template ([.github/ISSUE_TEMPLATE.yml](./.github/ISSUE_TEMPLATE.yml))
* GitHub CI/CD workflows to publish your library packages when creating a release ([.github/workflows/builds.yml](./.github/workflows/builds.yml))
* An SConstruct file with various functions, such as boilerplate for [Adding documentation](https://docs.godotengine.org/en/stable/tutorials/scripting/cpp/gdextension_docs_system.html)

## Usage - Template

To use this template, log in to GitHub and click the green "Use this template" button at the top of the repository page. This will let you create a copy of this repository with a clean git history.

To get started with your new GDExtension, do the following:

* clone your repository to your local computer
* initialize the godot-cpp git submodule via `git submodule update --init`
* change the name of the compiled library file inside the [SConstruct](./SConstruct) file by modifying the `libname` string.
  * change the paths of the to be loaded library name inside the [project/bin/example.gdextension](game/bin/example.gdextension) file, by replacing `example` with the name you chose for `libname`.
* change the `entry_symbol` string inside [project/bin/example.gdextension](game/bin/example.gdextension) file.
  * rename the `example_library_init` function in [src/register_types.cpp](extension/register_types.cpp) to the same name you chose for `entry_symbol`.
* change the name of the `game` file

Now, you can build the project with the following command:

```shell
scons
```

If the build command worked, you can test it with the [project](game) project. Import it into Godot, open it, and launch the main scene. You should see it print the following line in the console:

```
Type: 24
```

### Configuring an IDE
You can develop your own extension with any text editor and by invoking scons on the command line, but if you want to work with an IDE (Integrated Development Environment), you can use a compilation database file called `compile_commands.json`. Most IDEs should automatically identify this file, and self-configure appropriately.
To generate the database file, you can run one of the following commands in the project root directory:
```shell
# Generate compile_commands.json while compiling
scons compiledb=yes

# Generate compile_commands.json without compiling
scons compiledb=yes compile_commands.json
```

## Usage - Actions

This repository comes with continuous integration (CI) through a GitHub action that tests building the GDExtension.
It triggers automatically for each pushed change. You can find and edit it in [builds.yml](.github/workflows/ci.yml).

There is also a workflow ([make_build.yml](.github/workflows/make_build.yml)) that builds the GDExtension for all supported platforms that you can use to create releases.
You can trigger this workflow manually from the `Actions` tab on GitHub.
After it is complete, you can find the file `godot-cpp-template.zip` in the `Artifacts` section of the workflow run.

![Package Icon](/media/game-icon-black-transparent-256x256.png)

# Godot Game Template
![GitHub commit activity](https://img.shields.io/github/commit-activity/m/Maaack/Godot-Game-Template)
![GitHub Release Date](https://img.shields.io/github/release-date/Maaack/Godot-Game-Template)
[![Discord members](https://img.shields.io/discord/772191827570720798.svg?label=&logo=discord&logoColor=ffffff)](https://discord.gg/AyZrJh5AMp)

This template has a main menu, options menus, pause menu, credits, scene loader, extra tools, and an example game scene.

For *Godot 4.8* (4.4+ compatible)

[Example on itch.io](https://maaack.itch.io/godot-game-template)

This template was originally made for Godot Wild Jam. To avoid ethical concerns and to be compatible with that jam, this repo has a no AI/LLM-generated output policy. Please open an [issue](https://github.com/Maaack/Godot-Game-Template/issues) if there is a violation.

## Objective

Setup menus and accessibility features in about 15 minutes.

The template can be the start of a new project, or plug into an existing one. It is game agnostic (2D or 3D) and can work with multiple target resolutions, up to 4k and down to 640x360. It's meant to cover the needs for a typical game jam, while remaining scalable and extensible enough to support commercial games.

## Choosing A Template

The *Game Template* is the original fully featured template. The *Minimal Game Template* is intended for devs new to Godot or those who find the full *Game Template* excessive. The *Menus Template* is for devs experienced with Godot who already have a game scene, only want menus, and can follow documentation for integrating them together.

| Features | Game Template  ([link](https://github.com/Maaack/Godot-Game-Template)) | Minimal Game Template  ([link](https://github.com/Maaack/Godot-Minimal-Game-Template)) | Menus Template ([link](https://github.com/Maaack/Godot-Menus-Template)) |
| :-------:  | :-------: | :-------: | :-------: |
| Main Menu | :green_circle: | :green_circle: | :green_circle: |
| [Options Menus](https://github.com/Maaack/Godot-Options-Menus) | :green_circle: | :green_circle: | :green_circle: |
| [Credits Scene](https://github.com/Maaack/Godot-Credits-Scene) | :green_circle: | :large_blue_diamond: | :green_circle: |
| Game Scene | :green_circle: | :large_blue_diamond: | :x: |
| Level Manager | :green_circle: | :green_circle: | :x: |
| Game Auto-Save | :green_circle: | :x: | :x: |
| [Scene Loader](https://github.com/Maaack/Godot-Scene-Loader) | :green_circle: | :purple_square: | :purple_square: |
| [Music Controller](https://github.com/Maaack/Godot-Music-Controller) | :green_circle: | :purple_square: | :purple_square: |
| [UI Sound Controller](https://github.com/Maaack/Godot-UI-Sound-Controller) | :green_circle: | :purple_square: | :purple_square: |
| [Plugin Updater](https://github.com/Maaack/Godot-Plugin-Updater) | :green_circle: | :green_circle: | :green_circle: |

**Key: :green_circle: Included, :large_blue_diamond: Simplified, :purple_square: Available Separately, :x: Not Available**

More options are available from the [plugin suite](/docs/PluginSuite.md).

## Installation

*Maaack's Game Template* is available in both the *Godot Asset Library* and the *Godot Asset Store*. It is available as both a template and a plugin, meaning it can be used to start a new project, or added to an existing project.

### New Project
While in the *Godot Project Manager*:

1.  Go to the **Asset Store** tab.
2.  Search for "Maaack's Game Template".
3.  Click on the result to open the template details.
4.  Click to **Download**.
5.  Give the project a new name and destination.
6.  Click to **Install & Edit**.
7.  Continue with the [Basic Setup](/docs/BasicSetup.md).

### Existing Project
While editing a project in *Godot*:

1.  Go to the **Asset Store** tab.
2.  Search for "Maaack's Game Template Addon".
3.  Click on the result to open the plugin details.
4.  Click to **Download**.
5.  Check that contents are getting installed to `addons/` and if there are any conflicts.
Conflicts that are safe to ignore:
    -  `addons/plugin_updater/`
    -  `addons/clean_copy_examples/`
    -  `addons/maaacks_scene_loader/`
    -  `addons/maaacks_music_controller/`
    -  `addons/maaacks_ui_sound_controller/`
6.  Click to **Install**.
7.  Reload the project (you may see errors before you do this).
8.  Enable the plugin(s) from the **Project > Project Settings > Plugins** tab.
    1.  Optionally, enable the following:
        -  *Plugin Updater*
        -  *Maaack's Scene Loader*
        -  *Maaack's Music Controller*
        -  *Maaack's UI Sound Controller*
    2.  Enable *Maaack's Game Template*.
    3.  If it's enabled for the first time, the setup wizard will start.
        Close the window behind it and complete the setup wizard.
9.  Continue with the [Basic Setup](/docs/BasicSetup.md).

## Usage

[Basic Setup](/docs/BasicSetup.md) is done through the setup wizard at **Project > Tools > Run Maaack's Game Template Setup...**.

As part of setup, example scenes are copied out of `/addons/` into a desired folder (project root by default). These can be edited to fit requirements.

### More Documentation

[Feature List](/docs/FeatureList.md)
[Main Menu Setup](/docs/MainMenuSetup.md)
[Options Menu Setup](/docs/OptionsMenuSetup.md)
[Game Scene Setup](/docs/GameSceneSetup.md)
[Updating Credits](/docs/UpdatingCredits.md)
[Blending Music](/docs/BlendingMusic.md)
[Adding UI Sound Effects](/docs/AddingUISFX.md)
[Loading Scenes](/docs/LoadingScenes.md)
[Input Remapping Menus](/docs/InputRemappingMenus.md)
[Input Icon Mapping](/docs/InputIconMapping.md)
[Joypad Inputs](/docs/JoypadInputs.md)
[Game Saving](/docs/GameSaving.md)
[How Parts Work](/docs/HowPartsWork.md)
[Moving Files](/docs/MovingFiles.md)
[Uploading to itch.io](/docs/UploadingToItchIo.md)
[Build and Publish Your Game Using CICD](/docs/BuildAndPublish.md)
[Automatic Updating](/docs/AutomaticUpdating.md)
[Exhibiting Your Game](/docs/Exhibiting.md)

## Media

### Videos

[![Quick Intro Video](https://img.youtube.com/vi/U9CB3vKINVw/hqdefault.jpg)](https://youtu.be/U9CB3vKINVw)
[More Videos](/docs/Videos.md)

### Screenshots

![Main Menu](/media/screenshot-6-main-menu-5.png)
![Key Rebinding](/media/screenshot-6-input-list-8.png)
![Audio Controls](/media/screenshot-6-audio-options-2.png)
[More Screenshots](/docs/Screenshots.md)

## Featured Games

| Crumbling Castle | Dungeon Bodega Simulator | Lucky Break |
| :-------:| :-------: | :-------: |
| ![Crumbling Castle](/media/thumbnail-game-crumbling-castle.png) | ![Dungeon Bodega Simulator](/media/thumbnail-game-dungeon-bodega-simulator.png) | ![Lucky Break](/media/thumbnail-game-lucky-break.png) |
| [Play on itch.io](https://maaack.itch.io/crumbling-castle) |  [Play on Steam](https://store.steampowered.com/app/3458180/Dungeon_Bodega_Simulator/)  | [Play on Steam](https://store.steampowered.com/app/4155880/Lucky_Break/)  |

[All Shared Games](/docs/GamesMade.md)

## Community

Join the [Discord server](https://discord.gg/AyZrJh5AMp) and share your work with others. It's also a space for getting or giving feedback, and asking for help.

## Links
[Attribution](/addons/maaacks_game_template/ATTRIBUTION.md)
[License](/addons/maaacks_game_template/LICENSE.txt)
[Godot Asset Store - Template](https://store.godotengine.org/asset/maaack/maaacks-game-template/)
[Godot Asset Store - Addon](https://store.godotengine.org/asset/maaack/maaacks-game-template-addon/)
[Godot Asset Library - Template](https://godotengine.org/asset-library/asset/2703)
[Godot Asset Library - Plugin](https://godotengine.org/asset-library/asset/2709)
