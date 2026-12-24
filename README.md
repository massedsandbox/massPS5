<div align="center">

# massPS5

### A new generation of console-inspired interfaces on Windows.

**Новый взгляд на консольный интерфейс. Даже на старых ПК.**

[![Platform](https://img.shields.io/badge/Platform-Windows-0078D4?style=for-the-badge)](https://github.com/massedsandbox/massPS5)
[![Language](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge)](https://github.com/massedsandbox/massPS5)
[![Status](https://img.shields.io/badge/Status-Preview-5865F2?style=for-the-badge)](https://github.com/massedsandbox/massPS5/releases)

[**Downloads**](https://github.com/massedsandbox/massPS5/releases) · [**Development builds**](https://github.com/massedsandbox/massPS5/actions) · [**Report a bug**](https://github.com/massedsandbox/massPS5/issues)

</div>

---

## Discover massPS5

**massPS5** — независимый экспериментальный проект massProject, вдохновлённый интерфейсом PlayStation 5 образца 2020 года. Это нативное приложение для Windows, написанное на C++, а не веб-страница, эмулятор или порт оригинальной прошивки.

Наша цель — передать атмосферу консольного интерфейса: от первого включения и выбора пользователя до домашнего экрана, музыки и плавных переходов. Отдельное направление проекта — поддержка старых компьютеров.

## Features

- **Console experience** — загрузочная последовательность, Games / Media, анимированные плитки и Control Center.
- **Personal space** — локальные пользователи, профили, создание и удаление дополнительного аккаунта.
- **Sound design** — синтезированная фоновая музыка и звуки навигации.
- **Play** — три оригинальные мини-игры: Neon Runner, Pixel Breakout и Astro Dodge.
- **Settings** — звук, полноэкранный режим, сведения о системе, диске и сети.
- **Plus** — бесплатная локальная симуляция подписки, без платежей и подключения к PSN.
- **Web** — встроенный браузер на WebView2 в Standard Edition.

## Choose your edition

| | Standard | Lite | XP Edition |
|:--|:--|:--|:--|
| Executable | `massPS5.exe` | `massPS5-Lite.exe` | `massPS5-XP.exe` |
| Target OS | Windows 10/11 | Windows 7 SP1 | Windows XP SP3 |
| Architecture | x64 | x86 | x86 |
| Renderer | Direct3D 11 / Direct2D | GDI | GDI |
| Frame rate target | 60 FPS | 30 FPS | 30 FPS |
| Embedded browser | Yes | No | No |
| Development status | Preview | Experimental | Experimental |

> **Compatibility notice:** Windows versions and frame rates above are development targets, not certified requirements or measured performance. Legacy editions share a lightweight codebase. Feature parity and operation on real XP/7 installations are still being tested. Earlier Legacy builds contain only a basic interface.

## Getting started

1. Open [Releases](https://github.com/massedsandbox/massPS5/releases) and choose the executable for your system.
2. If a release is not available, use [GitHub Actions](https://github.com/massedsandbox/massPS5/actions) and download an artifact from a successful workflow run (GitHub sign-in may be required).
3. Extract the archive if necessary and launch the executable.
4. Press Enter to continue through the startup screen.

Standard Edition requires a compatible Direct3D 11 graphics device. Its browser additionally requires Microsoft Edge WebView2 Runtime. Legacy editions do not require WebView2.

### Controls

| Key | Action |
|:--|:--|
| Arrow keys | Navigate menus and move in mini-games |
| Enter | Select / confirm |
| Esc | Back / exit mini-game / switch user |
| Tab | Games / Media |
| F2 | Control Center |
| F11 | Toggle fullscreen |
| Delete | Remove the additional local user on the login screen |

## Under the hood

```text
massPS5/
├── src/
│   ├── main.cpp       # Standard renderer and interface
│   └── legacy.cpp     # Lightweight Win32 / GDI port
├── docs/
│   └── index.html    # Project website
└── .github/
    └── workflows/
        ├── build.yml  # MSVC x64 build
        └── legacy.yml # MinGW x86 build
```

Standard uses Direct3D 11, Direct2D and DirectWrite. Legacy uses Win32 GDI with a reusable off-screen buffer, cached fonts, fewer particles and a 33 ms timer. Audio uses Windows multimedia APIs. Local preferences and the additional user name are stored in the current user's Windows registry.

### Build from source

Clone the repository:

```bash
git clone https://github.com/massedsandbox/massPS5.git
cd massPS5
```

The reproducible build commands and dependencies are defined in [Standard workflow](.github/workflows/build.yml) and [Legacy workflow](.github/workflows/legacy.yml). Standard uses MSVC and the WebView2 SDK; Legacy targets x86 using MinGW. GitHub Actions publishes build artifacts when compilation succeeds.

## Roadmap

- [x] Native Windows interface and navigation
- [x] Local profiles and settings in Standard
- [x] Original mini-games and synthesized audio in Standard
- [x] Initial x86 Legacy build
- [ ] Verify expanded Legacy port on Windows XP and Windows 7
- [ ] Improve icon accuracy, animation quality and performance
- [ ] Expand applications, games and controller support
- [ ] Improve stability and accessibility across editions

## Important information

massPS5 does not run commercial PS5 games, connect to PlayStation Network, grant an actual PlayStation Plus subscription or include Sony firmware. Some application tiles are local simulations or shortcuts rather than full implementations. This is preview software; bugs and differences between editions are expected.

Windows XP and Windows 7 are unsupported operating systems. We recommend testing Legacy editions offline or in an isolated virtual machine.

Found a bug? [Open an issue](https://github.com/massedsandbox/massPS5/issues/new) with your edition, build number, Windows version, steps to reproduce and a screenshot if possible.

---

<div align="center">

### Built for enthusiasts. Made with passion.

**massPS5 — независимый проект, не связанный с Sony Interactive Entertainment.**

PlayStation and PS5 are trademarks of their respective owners.

**С любовью, massProject. ❤️**

</div>
