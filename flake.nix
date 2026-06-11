{
  description = "APS Pêndulo";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
  };

  outputs = { self, nixpkgs }: let
    system = "x86_64-linux";
    pkgs = import nixpkgs { inherit system; };

    opencv-gtk = pkgs.opencv.override { enableGtk2 = true; };

  in {
    packages.${system}.default = pkgs.stdenv.mkDerivation {
      pname = "pendulum";
      version = "1.0";
      src = ./.;

      nativeBuildInputs = [ pkgs.cmake pkgs.pkg-config ];
      buildInputs = [ opencv-gtk ];
    };

    devShells.${system}.default = pkgs.mkShell {
      buildInputs = [ pkgs.gdb pkgs.cmake pkgs.pkg-config opencv-gtk ];

      shellHook = ''
        echo "Nix shell iniciado. Para compilar:"
        echo "  cmake -B build && cmake --build build"
        echo "  ./build/pendulum"
      '';
    };
  };
}
