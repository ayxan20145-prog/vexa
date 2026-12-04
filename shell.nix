{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  packages = with pkgs; [
    xmake
    cmake
    ninja
    pkg-config

    sdl3
    sdl3-ttf
  ];

  shellHook = ''
    # Xmake expects libsdl3_ttf, while Nix provides sdl3-ttf.
    export XMAKE_PKGCONFIG_DIR="$PWD/.xmake-pkgconfig"

    mkdir -p "$XMAKE_PKGCONFIG_DIR"

    cat > "$XMAKE_PKGCONFIG_DIR/libsdl3_ttf.pc" <<'EOF'
Name: libsdl3_ttf
Description: SDL3_ttf compatibility alias
Version: 3.2.2
Requires: sdl3-ttf
EOF

    export PKG_CONFIG_PATH="$XMAKE_PKGCONFIG_DIR:$PKG_CONFIG_PATH"

    echo "Vexa development environment loaded."
    echo "SDL3: $(pkg-config --modversion sdl3)"
    echo "SDL3_ttf: $(pkg-config --modversion sdl3-ttf)"
  '';
}