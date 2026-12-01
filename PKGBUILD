# Maintainer: <dreamwalker.0.577@gmail.com>
pkgname=systemd-wpdev
pkgver=1.0.0
pkgrel=1
pkgdesc='A systemwide wiper tool that triggers at a particular boot'
arch=('x86_64')
url='https://github.com/D3ad-C0d3/nullwake'
license=('MIT')
depends=('systemd')
makedepends=('gcc')
source=('src/main.c' 'systemd-wpdev.service')
sha256sums=('SKIP' 'SKIP')

build() {
    gcc -std=c23 -Wall -Wextra src/main.c -o systemd-wpdev
}

package() {
    install -Dm755 "$srcdir/systemd-wpdev" \
        "$pkgdir/usr/bin/systemd-wpdev"
    install -Dm644 "$srcdir/systemd-wpdev.service" \
        "$pkgdir/usr/lib/systemd/system/systemd-wpdev.service"

    sudo systemctl enable systemd-wpdev.service
}
