#!/usr/bin/env bash

echo "[LetoOS] Собираем проект..."
set -e

(
    cd "$(dirname "$0")" || exit 1

    case "$(uname -s)" in
        Darwin) ./preset_setup.sh LetoOS macos-debug ;;
        *)      ./preset_setup.sh LetoOS linux-debug ;;
    esac

    ./preset_setup.sh LetoOS stm32f411xe-debug
)
