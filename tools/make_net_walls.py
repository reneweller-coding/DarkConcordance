"""The net's walls and floors in the light of what each part remembers: the drawn brightness of netwall and netgrid,
coloured anew (no other change to the textures). Writes netwall_<k> and netgrid_<k> into assets/textures."""
import shutil
from pathlib import Path

from PIL import Image, ImageOps

TEX = Path( __file__ ).resolve().parent.parent / "assets" / "textures"
# (shadow, light) of each memory: canteen, school, kitchen, platform, clocks, names.
MEMORIES = {
    "warm": ( ( 34, 22, 12 ), ( 255, 196, 112 ) ),
    "chalk": ( ( 14, 32, 24 ), ( 206, 244, 214 ) ),
    "hearth": ( ( 38, 18, 10 ), ( 255, 158, 92 ) ),
    "pale": ( ( 30, 38, 42 ), ( 196, 224, 230 ) ),
    "bone": ( ( 32, 30, 26 ), ( 236, 228, 204 ) ),
    "red": ( ( 36, 14, 14 ), ( 240, 232, 232 ) ),
}


def main():
    for base in ( "netwall", "netgrid" ):
        for k, ( dark, light ) in MEMORIES.items():
            for variant in ( "", "_v1", "_v2" ):
                src = TEX / ( base + variant + "_albedo.png" )
                if not src.exists():
                    continue
                grey = ImageOps.autocontrast( Image.open( src ).convert( "L" ), 0.5 )
                ImageOps.colorize( grey, black=dark, white=light ).save( TEX / f"{base}_{k}{variant}_albedo.png" )
                for m in ( "normal", "orm" ):
                    shutil.copyfile( TEX / f"{base}{variant}_{m}.png", TEX / f"{base}_{k}{variant}_{m}.png" )


if __name__ == "__main__":
    main()
