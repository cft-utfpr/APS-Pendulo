{
  description = "APS Pêndulo";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
  };

  outputs = { self, nixpkgs }: let
    system = "x86_64-linux";
    pkgs = import nixpkgs { inherit system; };
  in {
    devShells.${system}.default = pkgs.mkShell {
      buildInputs = with pkgs; [
        gdb
        cmake
        pkg-config

        (opencv.override {
          enableGtk2 = true;
        })
        
      ];

      shellHook = ''
        echo "Nix shell started"
      '';
    };
  };
}
