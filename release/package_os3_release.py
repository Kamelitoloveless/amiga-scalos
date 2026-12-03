#!/usr/bin/env python3
"""Stage the OS3 installer package under release/ScalosBeta."""

from pathlib import Path
import os
import shutil


ROOT = Path(__file__).resolve().parents[1]
RELEASE_ROOT = ROOT / "release"
OUTPUT = RELEASE_ROOT / "ScalosBeta"


class Package:
    def __init__(self, destination: Path) -> None:
        self.destination = destination

    def copy_file(self, source: Path, relative_destination: str) -> None:
        if not source.is_file():
            raise FileNotFoundError(f"Required release input is missing: {source}")

        destination = self.destination / relative_destination
        destination.parent.mkdir(parents=True, exist_ok=True)
        if destination.exists():
            if destination.read_bytes() != source.read_bytes():
                raise RuntimeError(f"Conflicting release files for {destination}")
            return
        shutil.copy2(source, destination)

    def copy_tree(self, source: Path, relative_destination: str) -> None:
        if not source.is_dir():
            raise FileNotFoundError(f"Required release directory is missing: {source}")

        for path in sorted(source.rglob("*")):
            if path.is_file() and is_os3_file(path):
                relative_path = path.relative_to(source)
                self.copy_file(path, str(Path(relative_destination) / relative_path))

    def copy_built_outputs(
        self, source_root: Path, suffix: str, destination: str
    ) -> None:
        matches = [
            path
            for path in source_root.rglob(f"*{suffix}")
            if ".bin_os3" in path.parts and not path.name.endswith(".debug")
        ]
        if not matches:
            raise FileNotFoundError(f"No OS3 {suffix} outputs found under {source_root}")
        for path in sorted(matches):
            self.copy_file(path, str(Path(destination) / path.name))


def is_os3_file(path: Path) -> bool:
    name = path.name.casefold()
    return not (
        name.endswith((".mos", ".elf", ".ppc"))
        or "_ppc" in name
        or ".mos." in name
    )


def copy_catalogs(package: Package) -> None:
    source_roots = ("main", "Modules", "Plugins", "Prefs", "Extras")
    for root_name in source_roots:
        source_root = ROOT / root_name
        for source in sorted(source_root.rglob("*.catalog")):
            relative_parts = source.relative_to(source_root).parts
            for index, part in enumerate(relative_parts):
                if part.casefold() != "catalogs":
                    continue
                if (
                    len(relative_parts) > index + 3
                    and relative_parts[index + 2].casefold() == "scalos"
                ):
                    language = relative_parts[index + 1].casefold()
                    package.copy_file(
                        source,
                        str(Path("Catalogs") / language / "Scalos" / source.name),
                    )
                break


def populate(package: Package) -> None:
    for directory in (
        "GFX",
        "Icondatatypes/Datatypes",
        "Libs",
        "Modules",
        "Prefs",
        "Plugins/FileTypes",
        "Plugins/Menu",
        "Plugins/OOP",
        "Plugins/Preview",
        "Tools",
        "c",
        "env-archive",
        "Themes",
    ):
        (package.destination / directory).mkdir(parents=True, exist_ok=True)

    for source, target in (
        ("ScalosBeta.info", "ScalosBeta.info"),
        ("main/.bin_os3/Scalos", "Scalos"),
        ("main/Scalos.info", "Scalos.info"),
        ("Installer/Install3.5_ScalosBeta", "Install3.5_ScalosBeta"),
        ("Installer/Install3.5_ScalosBeta.info", "Install3.5_ScalosBeta.info"),
        ("Installer/Matrix_Copyright.txt", "Matrix_Copyright.txt"),
        ("History", "History"),
        ("readme.txt", "Readme.txt"),
        ("LEGAL", "LEGAL"),
        ("gpl-3.0.txt", "gpl-3.0.txt"),
        ("lgpl-3.0.txt", "lgpl-3.0.txt"),
        ("main/Tools/.bin_os3/LoadWB.Scalos", "c/LoadWB"),
        ("main/Tools/.bin_os3/ScalosCtrl", "Tools/ScalosCtrl"),
    ):
        package.copy_file(ROOT / source, target)

    for source_name, target_name in (
        ("VGA.png", "VGA.png"),
        ("MVGA.png", "MVGA.png"),
        ("SVGA.png", "SVGA.png"),
        ("StatusBar.iff", "StatusBar.iff"),
        ("Pointericons.iff", "PointerIcons.iff"),
        ("def_Iconify.iff", "def_iconify.iff"),
    ):
        package.copy_file(
            ROOT / "Installer/GFX" / source_name,
            f"GFX/{target_name}",
        )
    package.copy_tree(ROOT / "Default_Theme", "Themes/default")
    package.copy_file(ROOT / "main/envarc/deficons.prefs", "env-archive/deficons.prefs")
    package.copy_tree(ROOT / "main/envarc/scalos.68K", "env-archive/scalos.68k")

    prefs_programs = {
        "FileTypes": "Scalos_FileTypes",
        "MainPrefs": "Scalos_Prefs",
        "Menu": "Scalos_Menu",
        "Palette": "Scalos_Palette",
        "Pattern": "Scalos_Pattern",
    }
    for directory, program in prefs_programs.items():
        package.copy_file(
            ROOT / f"Prefs/{directory}/.bin_os3/{program}",
            f"Prefs/{program.replace('_', ' ')}",
        )
        package.copy_file(
            ROOT / f"Prefs/{directory}/{program}.info",
            f"Prefs/{program.replace('_', ' ')}.info",
        )

    package.copy_built_outputs(ROOT / "datatypes", ".datatype", "Icondatatypes/Datatypes")
    package.copy_built_outputs(ROOT / "libraries", ".library", "Libs")
    package.copy_built_outputs(ROOT / "Modules", ".module", "Modules")

    for source in sorted((ROOT / "libs").glob("*.library")):
        package.copy_file(source, f"Libs/{source.name}")

    for source in sorted((ROOT / "Plugins").rglob("*")):
        if (
            not source.is_file()
            or ".bin_os3" not in source.parts
            or source.name.endswith(".debug")
            or source.suffix not in (".plugin", ".prefsplugin", ".pvplugin")
        ):
            continue

        relative = source.relative_to(ROOT / "Plugins")
        category = relative.parts[0]
        if category == "Prefs":
            destination = Path("Prefs") / source.name
        else:
            destination = Path("Plugins") / category / source.name
        package.copy_file(source, str(destination))

    extra_files = (
        "browse.script",
        "CreateDefaultIcon",
        "CreateTrash",
        "CreateTrash.68k",
        "CreateTrash.68k.info",
        "CreateTrash.info",
        "NewIconUtil",
        "OpenLocation_CA",
        "OpenLocation_CA.info",
        "OpenLocation_CA.readme",
        "OpenLocation_CA.readme.info",
        "OpenLocation_MUI",
        "OpenLocation_MUI.info",
        "OpenShell",
        "open_volume.rexx",
        "opendrawer.68k",
        "opendrawer.68k.info",
        "PictIcon",
        "run.script",
    )
    for name in extra_files:
        package.copy_file(ROOT / "Extras" / name, f"Tools/{name}")

    for directory in ("Scalos_Comment", "Scalos_GetHidden"):
        package.copy_tree(ROOT / "Extras" / directory, f"Tools/{directory}")

    copy_catalogs(package)


def validate(destination: Path) -> None:
    required = (
        "Scalos",
        "Scalos.info",
        "ScalosBeta.info",
        "Install3.5_ScalosBeta",
        "History",
        "Readme.txt",
        "Libs/iconobject.library",
        "Libs/preferences.library",
        "Libs/sqlite3.library",
        "Libs/scalosgfx.library",
        "Libs/popupmenu.library",
        "Libs/guigfx.library",
        "Libs/render.library",
        "Icondatatypes/Datatypes/amigaiconobj35.datatype",
        "Icondatatypes/Datatypes/amigaiconobject.datatype",
        "Icondatatypes/Datatypes/glowiconobject.datatype",
        "Icondatatypes/Datatypes/iconobject.datatype",
        "Icondatatypes/Datatypes/newiconobject.datatype",
        "Icondatatypes/Datatypes/pngiconobject.datatype",
        "Modules/IconProperties.module",
        "Modules/WindowProperties.module",
        "Modules/Delete.module",
        "Modules/Empty_Trashcan.module",
        "Modules/Exchange.module",
        "Modules/Execute_Command.module",
        "Modules/Find.module",
        "Modules/Format_Disk.module",
        "Modules/Information.module",
        "Modules/NewDrawer.module",
        "Modules/Rename.module",
        "Modules/Updater.module",
        "Prefs/Scalos Prefs",
        "Prefs/Scalos Menu",
        "Prefs/Scalos FileTypes",
        "Prefs/Scalos Palette",
        "Prefs/Scalos Pattern",
        "Plugins/FileTypes/drawercontents.plugin",
        "Plugins/FileTypes/picturedimensions.plugin",
        "Plugins/FileTypes/exifpicture.plugin",
        "Plugins/OOP/devicefilter.plugin",
        "Plugins/OOP/persist.plugin",
        "Plugins/OOP/title_clock.plugin",
        "Plugins/OOP/title_freepens.plugin",
        "Plugins/OOP/volumegauge.plugin",
        "Plugins/OOP/wb39.plugin",
        "Plugins/OOP/wbrexx.plugin",
        "Plugins/OOP/xtwindows.plugin",
        "Plugins/Preview/defpicture.pvplugin",
        "Plugins/Preview/jpegpicture.pvplugin",
        "Plugins/Preview/pngpicture.pvplugin",
        "Plugins/Preview/video.pvplugin",
        "c/LoadWB",
        "env-archive/scalos.68k/scalos.prefs",
        "Themes/default/ScalosLogo",
        "GFX/VGA.png",
        "Catalogs/deutsch/Scalos/Scalos.catalog",
        "Catalogs/français/Scalos/Scalos.catalog",
    )
    missing = [path for path in required if not (destination / path).is_file()]
    if missing:
        raise RuntimeError("Release package is incomplete:\n  " + "\n  ".join(missing))

    forbidden = [
        path.relative_to(destination)
        for path in destination.rglob("*")
        if path.is_file() and not is_os3_file(path)
    ]
    if forbidden:
        raise RuntimeError(
            "Non-OS3 files found in release package:\n  "
            + "\n  ".join(map(str, forbidden))
        )


def main() -> None:
    RELEASE_ROOT.mkdir(parents=True, exist_ok=True)
    staging = RELEASE_ROOT / f".ScalosBeta.tmp-{os.getpid()}"
    if staging.exists():
        shutil.rmtree(staging)
    staging.mkdir()

    try:
        package = Package(staging)
        populate(package)
        validate(staging)
        if OUTPUT.is_symlink():
            raise RuntimeError(f"Refusing to replace symlink: {OUTPUT}")
        if OUTPUT.exists():
            shutil.rmtree(OUTPUT)
        staging.rename(OUTPUT)
    except Exception:
        if staging.exists():
            shutil.rmtree(staging)
        raise

    file_count = sum(1 for path in OUTPUT.rglob("*") if path.is_file())
    print(f"OS3 installer package created: {OUTPUT} ({file_count} files)")


if __name__ == "__main__":
    main()
