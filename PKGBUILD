# Maintainer: Tibor Bukovics <tiborbukovics@users.noreply.github.com>
pkgname=phantom-display
pkgver=1.3.0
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
    'daacabfe005de26f14528696075e3a5538d0b7d7b87824a31724b5003c238af5'
    '0d9202011a47bb79e356774229a3ad64dca7c5d527e25a8cfc70a5fa6ba4dc20'
    'c4b8ce61e04c0d587a6d61fc615713d9fbfb4b70e6f725faedd39ef20845a21a'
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
