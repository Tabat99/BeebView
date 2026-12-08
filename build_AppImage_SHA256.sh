#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-or-later
set -euo pipefail

root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
build="$root/out/build/appimage"
output="$root/installers"
version=
format=
stage_only=0

usage() {
    cat <<'HELP'
Usage: ./build_AppImage_SHA256.sh [--format appimage|deb|both] [--version VERSION] [--stage-only]

Build and test the Qt frontend, then package it as an AppImage, DEB, or both.
Choose a format at the prompt, or use --format for unattended builds.
The package version defaults to the project-root Version.txt.
--version overrides the package label and DEB metadata for this build.
DEB packaging also needs tools from dpkg-dev.
--stage-only leaves the selected package directories in out/ for inspection.

Pinned linuxdeploy tools are downloaded from GitHub and cached in out/tools.
Set LINUXDEPLOY or LINUXDEPLOY_PLUGIN_QT to an explicit trusted executable
path to override the corresponding pin. QMAKE selects Qt 6 and JOBS sets parallelism.
HELP
}

die() { printf 'BeebEmMint package build: %s\n' "$*" >&2; exit 1; }

tool_matches_hash() {
    local actual
    actual="$(sha256sum < "$1")" || return 1
    [[ ${actual%% *} == "$2" ]]
}

download_tool() {
    local destination="$1" url="$2" hash="$3" temporary
    if [[ -e $destination || -L $destination ]]; then
        [[ -f $destination && ! -L $destination ]] && tool_matches_hash "$destination" "$hash" ||
            die "Checksum verification failed for $destination. Remove that cached file and retry."
        return
    fi
    command -v curl >/dev/null || die 'Install curl to download the AppImage tools.'
    mkdir -p -- "$(dirname -- "$destination")"
    temporary="$(mktemp "$destination.XXXXXXXX")"
    printf 'Downloading %s\n' "$url"
    if ! curl --fail --location --retry 3 --connect-timeout 20 --max-time 300 \
        --proto '=https' --proto-redir '=https' --output "$temporary" "$url"; then
        rm -f -- "$temporary"
        die "Could not download $(basename -- "$destination")."
    fi
    if ! tool_matches_hash "$temporary" "$hash"; then
        rm -f -- "$temporary"
        die "Checksum verification failed for $(basename -- "$destination"). The upstream binary may have changed."
    fi
    mv -fT -- "$temporary" "$destination"
}

resolve_override() {
    local path="$1" variable="$2"
    if [[ $path != */* || ! -f $path || ! -x $path ]]; then
        die "$variable must point to an executable file."
    fi
    realpath -- "$path"
}

stage_appimage_tool() {
    local source="$1" target="$2" hash="$3"
    cp -- "$source" "$target"
    if [[ -n $hash ]] && ! tool_matches_hash "$target" "$hash"; then
        die "Checksum verification failed for staged tool $(basename -- "$target")."
    fi
    chmod +x -- "$target"
}

while (($#)); do
    case "$1" in
        --format)
            (($# >= 2)) || die '--format requires appimage, deb, or both.'
            format="$2"
            shift
            ;;
        --version)
            (($# >= 2)) || die '--version requires a value.'
            [[ $2 =~ ^[[:alnum:]][[:alnum:]_.+~-]*$ ]] || die 'Invalid version label.'
            version="$2"
            shift
            ;;
        --stage-only) stage_only=1 ;;
        --help|-h) usage; exit 0 ;;
        *) die "Unknown option $1. See --help." ;;
    esac
    shift
done

# Read the same release number that CMake embeds in the About dialog.
if [[ -z $version ]]; then
    version_file="$root/Version.txt"
    [[ -f $version_file && -r $version_file ]] || die "Cannot read $version_file."
    version="$(< "$version_file")"
    version="${version#"${version%%[![:space:]]*}"}"
    version="${version%"${version##*[![:space:]]}"}"
    [[ $version =~ ^[0-9]+[.][0-9]+-[0-9]+$ ]] ||
        die 'Version.txt must contain a version such as 4.23-5.'
fi

if [[ -z $format ]]; then
    if [[ -t 0 ]]; then
        printf 'Package format\n  1) AppImage\n  2) DEB\n  3) Both\n'
        read -r -p 'Choose [1]: ' format || die 'No format selected.'
    else
        format=appimage
    fi
fi

case "$format" in
    1|appimage|"") build_appimage=1; build_deb=0 ;;
    2|deb) build_appimage=0; build_deb=1 ;;
    3|both) build_appimage=1; build_deb=1 ;;
    *) die 'Choose AppImage, DEB, or both.' ;;
esac

if ((build_appimage)); then
    arch="$(uname -m)"
    case "$arch" in
        x86_64|aarch64) ;;
        *) die "Unsupported AppImage architecture $arch." ;;
    esac
fi

if ((build_deb)); then
    for tool in dpkg dpkg-deb dpkg-shlibdeps; do
        command -v "$tool" >/dev/null || die 'Install dpkg-dev to build a DEB.'
    done
    [[ $version =~ ^[0-9][[:alnum:].+~-]*$ ]] && dpkg --validate-version "$version" ||
        die "Invalid Debian package version: $version."
    deb_arch="$(dpkg --print-architecture)"
fi

for tool in cmake ctest; do
    command -v "$tool" >/dev/null || die "Install $tool before building."
done

if ((build_appimage && !stage_only)); then
    tools="$root/out/tools"
    deploy_name="linuxdeploy-$arch.AppImage"
    plugin_name="linuxdeploy-plugin-qt-$arch.AppImage"
    command -v sha256sum >/dev/null || die 'Install sha256sum to verify the AppImage tools.'
    # SHA-256 values from the official GitHub release asset metadata.
    case "$arch" in
        x86_64)
            deploy_hash=36afdc02a991409fc418c110ecc23b1d0e89b792b437551d64a165c585efb0a1
            plugin_hash=cfc1055b2b9dbc08412b579f20990b7b41a17b61beaa5847dc9477c96c9e9617
            ;;
        aarch64)
            deploy_hash=25703f02796c400e02126d3caa844048f6bc9701e38a723e3f2644346ecec287
            plugin_hash=d5b5a9020065cefda8c7af7c9500f686b23640eac50c88201a81752c6ee2e49c
            ;;
    esac
    if [[ -n ${LINUXDEPLOY:-} ]]; then
        deploy="$(resolve_override "$LINUXDEPLOY" LINUXDEPLOY)"
        deploy_hash=
    else
        deploy="$tools/$deploy_name"
        download_tool "$deploy" "https://github.com/linuxdeploy/linuxdeploy/releases/download/continuous/$deploy_name" "$deploy_hash"
    fi
    if [[ -n ${LINUXDEPLOY_PLUGIN_QT:-} ]]; then
        qt_plugin="$(resolve_override "$LINUXDEPLOY_PLUGIN_QT" LINUXDEPLOY_PLUGIN_QT)"
        plugin_hash=
    else
        qt_plugin="$tools/$plugin_name"
        download_tool "$qt_plugin" "https://github.com/linuxdeploy/linuxdeploy-plugin-qt/releases/download/continuous/$plugin_name" "$plugin_hash"
    fi

    qmake="${QMAKE:-}"
    if [[ -z $qmake ]]; then
        if [[ -x /usr/lib/qt6/bin/qmake ]]; then qmake=/usr/lib/qt6/bin/qmake
        else qmake="$(command -v qmake6 || true)"; fi
    fi
    [[ -n $qmake ]] || die 'Set QMAKE to the Qt 6 qmake executable.'
    qmake="$(command -v -- "$qmake")" || die 'QMAKE is missing or not executable.'
    qt_version="$("$qmake" -query QT_VERSION)"
    [[ $qt_version == 6.* ]] || die "QMAKE must be from Qt 6 (found $qt_version)."
    qt_platforms="$("$qmake" -query QT_INSTALL_PLUGINS)/platforms"
    [[ -f $qt_platforms/libqxcb.so ]] || die 'The Qt 6 XCB platform plugin is missing.'
    platforms=()
    for plugin in libqwayland.so libqwayland-generic.so libqwayland-egl.so; do
        if [[ -f $qt_platforms/$plugin ]]; then platforms+=("$plugin"); fi
    done
    ((${#platforms[@]})) || die 'Install the Qt 6 Wayland platform plugins.'
    [[ ! -f $qt_platforms/libqoffscreen.so ]] || platforms+=(libqoffscreen.so)
    extra_platforms="$(IFS=';'; printf '%s' "${platforms[*]}")"
fi

cmake -S "$root" -B "$build" -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=/usr -DBEEBEMMINT_QT=ON -DBEEBEMMINT_DESKTOP=ON
cmake --build "$build" --config Release --clean-first --parallel "${JOBS:-2}"
ctest --test-dir "$build" -C Release --output-on-failure

work="$(mktemp -d "$root/out/packages.XXXXXXXX")"
trap 'rm -rf -- "$work"' EXIT

publish_stage() {
    local source="$1" destination="$2"
    [[ ! -e $destination && ! -L $destination ]] ||
        die "Move or remove the existing staging directory first: $destination"
    mv -T -- "$source" "$destination"
    printf 'Staged runtime: %s\n' "$destination"
}

package_appimage() {
    appdir="$work/BeebEmMint.AppDir"
    DESTDIR="$appdir" cmake --install "$build" --config Release --component AppImage

    if ((stage_only)); then
        publish_stage "$appdir" "$root/out/BeebEmMint.AppDir"
        return
    fi

    name="BeebEmMint-${version}-$arch.AppImage"
    local tool_stage="$work/appimage-tools"
    mkdir -- "$tool_stage"
    stage_appimage_tool "$deploy" "$tool_stage/$deploy_name" "$deploy_hash"
    stage_appimage_tool "$qt_plugin" "$tool_stage/$plugin_name" "$plugin_hash"
    (
        cd -- "$work"
        PATH="$tool_stage:/usr/bin:/bin" QMAKE="$qmake" \
            APPIMAGE_EXTRACT_AND_RUN=1 ARCH="$arch" EXTRA_PLATFORM_PLUGINS="$extra_platforms" \
            LDAI_OUTPUT="$name" \
            "$tool_stage/$deploy_name" --appdir "$appdir" --executable "$appdir/usr/bin/BeebEmMintQt" \
            --desktop-file "$root/packaging/BeebEmMint.desktop" \
            --icon-file "$root/packaging/BeebEmMint.png" --plugin qt --output appimage
    )
    [[ -f $work/$name && -s $work/$name ]] || die "linuxdeploy did not produce $name."
    magic="$(od -An -t x1 -j 8 -N 3 "$work/$name" | tr -d '[:space:]')"
    [[ $magic == 414902 ]] || die 'The generated file is not a type 2 AppImage.'
    mkdir -p -- "$output"
    chmod +x -- "$work/$name"
    mv -fT -- "$work/$name" "$output/$name"
    printf 'Created AppImage: %s\n' "$output/$name"
}

package_deb() {
    local stage="$work/debian/beebemmint" dependencies name
    DESTDIR="$stage" cmake --install "$build" --config Release --component Deb
    mkdir -p -- "$stage/DEBIAN" "$work/debian"

    # dpkg-shlibdeps reads source-package metadata in its working directory.
    cat > "$work/debian/control" <<'CONTROL'
Source: beebemmint
Section: games
Priority: optional
Maintainer: mjd

Package: beebemmint
Architecture: any
Description: BBC Micro and Master Series emulator
CONTROL
    cat > "$stage/DEBIAN/control" <<CONTROL
Package: beebemmint
Version: $version
Architecture: $deb_arch
Section: games
Priority: optional
Maintainer: mjd
Recommends: qt6-wayland, espeak-ng, ffmpeg
Description: BBC Micro and Master Series emulator
 BeebEmMint is a Linux port of BeebEm with a Qt desktop frontend.
CONTROL
    dependencies="$(cd -- "$work" && dpkg-shlibdeps -O -e debian/beebemmint/usr/bin/BeebEmMintQt)" ||
        die 'Could not resolve the native shared-library dependencies.'
    [[ $dependencies == shlibs:Depends=* ]] || die 'No shared-library dependency list was generated.'

    printf 'Depends: %s, qt6-qpa-plugins\n' "${dependencies#shlibs:Depends=}" >> "$stage/DEBIAN/control"

    if ((stage_only)); then
        publish_stage "$stage" "$root/out/BeebEmMint.DebDir"
        return
    fi
    name="beebemmint_${version}_${deb_arch}.deb"
    mkdir -p -- "$output"
    TMPDIR="$work" dpkg-deb --root-owner-group --build "$stage" "$work/$name"
    TMPDIR="$work" dpkg-deb --info "$work/$name" >/dev/null
    mv -fT -- "$work/$name" "$output/$name"
    printf 'Created DEB: %s\n' "$output/$name"
}

if ((build_appimage)); then package_appimage; fi
if ((build_deb)); then package_deb; fi
