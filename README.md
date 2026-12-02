# Nord Settings

**The native system configuration application for NordOS.**

Nord Settings provides a discoverable graphical environment
for configuring operating-system behavior, connected devices,
appearance and personal preferences.

It is developed around Nord Toolkit, Nord Framework and
the Nord SoftGlass design language.

## System configuration

The current application contains configuration pages for:

- Accounts and system information.
- Appearance, wallpaper, fonts and icon themes.
- Display and input devices.
- Keyboard, mouse and touch input.
- Networking and Bluetooth.
- Sound, battery and power.
- Language, time and date.
- Notifications and privacy.
- Default applications and keyboard shortcuts.
- Desktop behavior.

Individual pages remain subject to native integration and
migration requirements.

## Design philosophy

Nord Settings follows the Nord Software principle of
function over form.

System capabilities should be discoverable through clear
graphical controls rather than requiring users to discover
undocumented commands or gestures.

Related settings should be organized around understandable
user intentions.

Nord SoftGlass provides a consistent vocabulary of controls,
navigation, tactile feedback and state-dependent appearance.

## Native architecture

Nord Settings consumes shared Toolkit controls and Framework
service clients.

The application should configure system behavior through
appropriate service interfaces and authorized operations.

Its purpose is to expose system capabilities, not bypass
the operating system's resource and permission boundaries.

Developer Mode is intended to provide authorized access
to Application Space while maintaining Kernel Space
separation. Its complete graphical implementation remains
future work.

## Development status

Nord Settings has been ported to the native Nord Toolkit.

Recent development includes:

- Native appearance settings integration.
- Native font configuration interfaces.
- Native image selectors.
- Shared Toolkit buttons and selection controls.
- Nord appearance preference integration.

The documented December 2026 native system upgrade recorded
115 passing Settings tests.

Existing executable names, installation paths and some
service identifiers retain their transitional Cutefish names.

Complete SoftGlass conformance and migration of all
configuration pages remain development objectives.

## Building

Use a compatible Nord Toolkit SDK and Nord Framework
client libraries.

The project requires CMake 3.16 or newer and C++20.

Conventional Linux development dependencies include ICU,
libcrypt, Fontconfig, Xcursor, xkbcommon, Expat and systemd
development libraries.

Configure and build:

    cmake -S . -B build
    cmake --build build

Run configured tests:

    ctest --test-dir build --output-on-failure

Configuration pages are organized in src/pages.

The SETTINGS_PAGES CMake option permits selection of
specific pages for development builds.

## Roadmap

- Complete native appearance and SoftGlass integration.
- Migrate remaining system configuration pages.
- Implement NordOS-specific configuration capabilities.
- Integrate subsystem management where appropriate.
- Implement graphical Developer Mode configuration.
- Establish Nord-owned application and package identities.

## Related projects

- [NordOS](https://github.com/serjykalstryke/NordOS)
- [Nord Toolkit](https://github.com/serjykalstryke/NordToolkit)
- [Nord Framework](https://github.com/serjykalstryke/NordFramework)

## History and license

Nord Settings originated from the Cutefish Settings application.

BSD-3-Clause. See [LICENSE](LICENSE).

Original copyright and attribution notices remain applicable.
