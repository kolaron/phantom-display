# Maintainer: Tibor Bukovics <tiborbukovics@users.noreply.github.com>
pkgname=phantom-display
pkgver=1.2.0
pkgrel=1
pkgdesc="Sunshine streaming add-on: headless virtual monitor for KDE Plasma"
arch=('x86_64')
url="https://github.com/nehrvim/phantom-display"
license=('MIT')
depends=(
    'glibc'
    'wayland'
    'kscreen'
    'python'
)
makedepends=(
    'gcc'
    'pkgconf'
    'wayland'
)
backup=('etc/phantom-display.conf')
optdepends=(
    'sunshine: the streaming host this add-on prepares a display for'
    'kwin: create the virtual output in a Plasma 6 Wayland session'
)
source=(
    "$pkgname.c"
    "$pkgname"
    "zkde-screencast-unstable-v1.xml"
    "$pkgname.conf"
    "$pkgname.kwin.desktop"
    "LICENSE"
)
# Checksums generated with: makepkg -g
sha256sums=(
    '13e321e9be906f451d4d4c6cc111f26bec5ce8aca230d816574540cb30ddc211'
    '53eb1560f4656f78d77037cafe238db5072c8f0e7ef624f2f27f690b88d168a5'
    '0d9202011a47bb79e356774229a3ad64dca7c5d527e25a8cfc70a5fa6ba4dc20'
    '13d90e606a396476d66e51cf66b1a11d1f965f834e695dc69f7961309df23026'
    'eb5964cc49a37ce5babe619be7cdbe8d4223fe8a7f8f88f99d8414353121fdc2'
    '64c78e6ea5753426f5a5caff42fd2d53fd7bebf1b70c9765e9676a0bdeb136aa'
)

prepare() {
    cd "$srcdir"
    wayland-scanner client-header \
        zkde-screencast-unstable-v1.xml \
        zkde-screencast-unstable-v1-client-protocol.h
    wayland-scanner private-code \
        zkde-screencast-unstable-v1.xml \
        zkde-screencast-unstable-v1-protocol.c
}

build() {
    cd "$srcdir"
    gcc \
        -O2 \
        -Wall -Wextra \
        $(pkg-config --cflags wayland-client) \
        "$pkgname.c" \
        zkde-screencast-unstable-v1-protocol.c \
        $(pkg-config --libs wayland-client) \
        -o "$pkgname-headless"
}

check() {
    cd "$srcdir"
    ./"$pkgname-headless" --help >/dev/null
    bash -n "$pkgname"
}

package() {
    cd "$srcdir"
    install -Dm755 "$pkgname-headless" "$pkgdir/usr/bin/$pkgname-headless"
    install -Dm755 "$pkgname" "$pkgdir/usr/bin/$pkgname"
    install -Dm644 "$pkgname.conf" "$pkgdir/etc/$pkgname.conf"
    install -Dm644 "$pkgname.kwin.desktop" \
        "$pkgdir/usr/share/applications/$pkgname.kwin.desktop"
    install -Dm644 zkde-screencast-unstable-v1.xml \
        "$pkgdir/usr/share/$pkgname/zkde-screencast-unstable-v1.xml"
    install -Dm644 LICENSE "$pkgdir/usr/share/licenses/$pkgname/LICENSE"
}
