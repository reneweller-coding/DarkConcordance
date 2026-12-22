"""The ship's and the market's screens and the pictograms at their doors, drawn (Pillow, no picture model).

Screens:  assets/textures/decals/display_<what>.png, glowing by their own picture: the bridge's main screens, the watch
          stations' boards, the plotting table and the picture that hangs over it, the cargo office's manifest, the
          guards' cameras, the sickbay's monitor; the market's prices, the Taxator's lots, the measuring stand. No words in them, only figures and marks: they are the same in
          every language.
Signs:    assets/textures/decals/sign_<role>.png, stencilled on the floor before a door: what lies behind it
          (Level::roomSigns).

Usage: python tools/make_screens.py     (draws all and enters them in decals.txt; tools/make_dress.py keeps them)
"""
import math
import os
import random

from PIL import Image, ImageDraw, ImageFilter, ImageFont

ROOT = os.path.join( os.path.dirname( os.path.abspath( __file__ ) ), ".." )
DECALS = os.path.join( ROOT, "assets", "textures", "decals" )
BACK, GRID = ( 6, 20, 30 ), ( 14, 52, 70 )
CYAN, PALE, DIM = ( 96, 206, 226 ), ( 214, 240, 246 ), ( 40, 112, 134 )
RED, AMBER, GREEN = ( 240, 74, 52 ), ( 246, 172, 74 ), ( 96, 226, 130 )


def font( size ):
    for name in ( "bahnschrift.ttf", "consola.ttf", "DejaVuSansMono.ttf" ):
        try:
            return ImageFont.truetype( name, size )
        except OSError:
            pass
    return ImageFont.load_default()


class Screen:
    """A screen drawn at twice its size: its grid, its frame."""

    def __init__( self, w, h, step=32, back=BACK ):
        self.w, self.h = w, h
        self.im = Image.new( "RGB", ( w * 2, h * 2 ), back )
        self.d = ImageDraw.Draw( self.im )
        self.rng = random.Random( w * 7 + h )
        if step:
            for x in range( 0, w, step ):
                self.line( [( x, 0 ), ( x, h )], GRID, 1 )
            for y in range( 0, h, step ):
                self.line( [( 0, y ), ( w, y )], GRID, 1 )

    def line( self, pts, k, width=2 ):
        self.d.line( [( x * 2, y * 2 ) for x, y in pts], fill=k, width=int( width * 2 ), joint="curve" )

    def box( self, x0, y0, x1, y1, fill=None, line=None, width=2, r=0 ):
        self.d.rounded_rectangle( ( x0 * 2, y0 * 2, x1 * 2, y1 * 2 ), r * 2, fill=fill, outline=line,
                                  width=int( width * 2 ) )

    def ring( self, x, y, rx, ry=None, line=None, fill=None, width=2 ):
        ry = ry or rx
        self.d.ellipse( ( ( x - rx ) * 2, ( y - ry ) * 2, ( x + rx ) * 2, ( y + ry ) * 2 ), fill=fill, outline=line,
                        width=int( width * 2 ) )

    def text( self, x, y, s, k, size, mid=False ):
        f = font( size * 2 )
        self.d.text( ( x * 2, y * 2 ), s, font=f, fill=k, anchor="mm" if mid else "lt" )

    def bars( self, x0, y0, x1, y1, n, k, hot=None ):
        for i in range( n ):
            v = 0.3 + 0.65 * self.rng.random()
            wide = ( x1 - x0 ) / n
            self.box( x0 + i * wide, y1 - ( y1 - y0 ) * v, x0 + ( i + 0.7 ) * wide, y1,
                      fill=hot if hot and v > 0.8 else k )

    def rows( self, x0, y0, x1, y1, n, k ):
        """Lines of what might be writing."""
        for i in range( n ):
            y, x = y0 + ( y1 - y0 ) * i / n, x0
            while x < x1 - 8:
                long = self.rng.randint( 6, 26 )
                self.box( x, y, min( x + long, x1 ), y + ( y1 - y0 ) / n * 0.45, fill=k if i else PALE )
                x += long + 5

    def save( self, name, corner=8, round_=False ):
        glow = self.im.filter( ImageFilter.GaussianBlur( 9 ) )
        im = Image.blend( self.im, Image.eval( glow, lambda v: min( 255, int( v * 1.5 ) ) ), 0.3 )
        im = im.resize( ( self.w, self.h ), Image.LANCZOS )
        mask = Image.new( "L", ( self.w * 2, self.h * 2 ), 0 )
        d = ImageDraw.Draw( mask )
        if round_:
            d.ellipse( ( 2, 2, self.w * 2 - 3, self.h * 2 - 3 ), fill=255 )
        else:
            d.rounded_rectangle( ( 0, 0, self.w * 2 - 1, self.h * 2 - 1 ), corner * 2, fill=255 )
        im.putalpha( mask.resize( ( self.w, self.h ), Image.LANCZOS ) )
        im.save( os.path.join( DECALS, name + ".png" ) )


def planet( s, x, y, r, k=( 150, 104, 74 ) ):
    """A lit globe with bands, the night side towards the lower right."""
    for i in range( int( r ), 0, -2 ):
        f = i / r
        s.ring( x - ( r - i ) * 0.35, y - ( r - i ) * 0.35, i,
                fill=tuple( int( c * ( 1.15 - 0.85 * f ) ) for c in k ) )
    s.ring( x, y, r, line=AMBER, width=1.5 )
    for a in ( 0.3, 0.62 ):
        s.ring( x, y, r, r * a, line=tuple( int( c * 0.5 ) for c in k ), width=1 )


def main_nav():
    """The way ahead: the Mill, the ship's course round it, the other ships."""
    s = Screen( 1024, 436, 48 )
    planet( s, 742, 236, 118 )
    for r in ( 170, 236, 310 ):
        s.ring( 742, 236, r, r * 0.46, line=DIM, width=1.5 )
    pts = []
    for i in range( 70 ):
        t = i / 69
        pts.append( ( 60 + 640 * t + 60 * math.sin( t * 3 ), 372 - 260 * t ** 0.6 + 70 * t * t ) )
    for i in range( 0, 69, 1 ):
        if i < 34 or i % 2 == 0:
            s.line( pts[i:i + 2], PALE if i < 34 else AMBER, 4 )
    x, y = pts[34]
    s.d.polygon( [( ( x + dx ) * 2, ( y + dy ) * 2 ) for dx, dy in ( ( 20, -7 ), ( -13, -13 ), ( -6, 4 ), ( -10, 16 ) )],
                 fill=PALE )
    s.ring( x, y, 32, line=CYAN, width=2.5 )
    for x, y, k in ( ( 560, 88, RED ), ( 606, 112, RED ), ( 512, 66, RED ), ( 902, 330, CYAN ), ( 330, 120, DIM ) ):
        s.d.polygon( [( x * 2, ( y - 9 ) * 2 ), ( ( x + 9 ) * 2, ( y + 7 ) * 2 ), ( ( x - 9 ) * 2, ( y + 7 ) * 2 )], fill=k )
        s.box( x - 16, y - 16, x + 16, y + 16, line=k, width=1.5 )
    s.rows( 30, 28, 250, 118, 5, DIM )
    s.text( 34, 138, "7.041", PALE, 46 )
    s.text( 34, 192, "-0.38", AMBER, 34 )
    for i in range( 33 ):
        s.line( [( 30 + i * 30, 424 ), ( 30 + i * 30, 412 if i % 4 else 402 )], CYAN, 2 )
    s.box( 3, 3, 1020, 432, line=DIM, width=3, r=8 )
    s.save( "display_nav" )


def main_ship():
    """The ship from the side: holds, link, ring; what is wrong in red."""
    s = Screen( 640, 420, 40 )
    y = 176
    for i in range( 6 ):
        hurt = i == 2
        s.box( 40 + i * 48, y - 46, 82 + i * 48, y + 46, fill=( 96, 26, 22 ) if hurt else ( 16, 66, 84 ),
               line=RED if hurt else CYAN, width=2.5, r=5 )
        for k in range( 3 ):
            s.box( 46 + i * 48, y - 36 + k * 26, 76 + i * 48, y - 18 + k * 26, line=RED if hurt else DIM, width=1.5 )
    s.box( 328, y - 12, 414, y + 12, fill=( 16, 66, 84 ), line=CYAN, width=2.5 )
    s.ring( 462, y, 36, 88, line=PALE, width=6 )
    s.ring( 462, y, 18, 60, line=DIM, width=3 )
    s.box( 496, y - 24, 576, y + 24, fill=( 16, 66, 84 ), line=CYAN, width=2.5, r=14 )
    for dy in ( -64, 64 ):
        s.d.polygon( [( 16 * 2, ( y + dy ) * 2 ), ( 60 * 2, ( y + dy * 0.7 ) * 2 ), ( 60 * 2, ( y + dy * 1.1 ) * 2 )], fill=AMBER )
    s.line( [( 160, y - 58 ), ( 160, 48 ), ( 210, 48 )], RED, 2.5 )
    s.box( 216, 34, 330, 62, fill=RED, r=3 )
    s.bars( 40, 300, 300, 392, 14, CYAN, RED )
    s.rows( 340, 306, 606, 392, 5, DIM )
    s.box( 3, 3, 636, 416, line=DIM, width=3, r=8 )
    s.save( "display_ship" )


def main_scan():
    """The long scan: rings of distance, a sweep, those who come."""
    s = Screen( 640, 420, 0 )
    x, y = 250, 210
    for i in range( 40 ):
        a = -100 + i
        s.d.pieslice( ( ( x - 186 ) * 2, ( y - 186 ) * 2, ( x + 186 ) * 2, ( y + 186 ) * 2 ), a, a + 1.4,
                      fill=( 8 + i // 3, 28 + i * 2, 38 + i * 2 ) )
    for r in ( 46, 93, 140, 186 ):
        s.ring( x, y, r, line=DIM if r < 186 else CYAN, width=2 )
    for a in range( 0, 360, 45 ):
        s.line( [( x, y ), ( x + 186 * math.cos( math.radians( a ) ), y + 186 * math.sin( math.radians( a ) ) )], GRID, 1.5 )
    s.ring( x, y, 7, fill=PALE )
    for dx, dy, k in ( ( 92, -98, RED ), ( 112, -76, RED ), ( 74, -120, RED ), ( 128, -100, RED ), ( -70, 40, CYAN ), ( -120, -60, DIM ) ):
        s.ring( x + dx, y + dy, 7, fill=k )
        s.line( [( x + dx, y + dy ), ( x + dx * 1.22, y + dy * 1.22 )], k, 1.5 )
    s.rows( 470, 40, 610, 170, 7, DIM )
    s.bars( 470, 220, 610, 380, 7, AMBER, RED )
    s.box( 3, 3, 636, 416, line=DIM, width=3, r=8 )
    s.save( "display_scan" )


def boards():
    """The stations' boards: five kinds, each a sloped desk's worth."""
    for n in range( 5 ):
        s = Screen( 384, 240, 24 )
        s.rng = random.Random( 31 + n )
        accent = ( CYAN, AMBER, GREEN, CYAN, AMBER )[n]
        if n == 0:   # a course
            s.ring( 120, 120, 84, line=DIM )
            s.ring( 120, 120, 50, line=DIM )
            s.ring( 120, 120, 17, fill=accent )
            s.d.arc( ( 72, 72, 408, 408 ), 200, 330, fill=PALE, width=9 )
            s.rows( 236, 26, 362, 210, 8, DIM )
        elif n == 1:   # loads
            s.bars( 20, 26, 364, 140, 16, accent, RED )
            s.rows( 20, 160, 364, 222, 4, DIM )
        elif n == 2:   # curves
            for k, a in ( ( accent, 0.0 ), ( PALE, 1.7 ), ( DIM, 3.1 ) ):
                s.line( [( 16 + i * 5.9, 84 + 44 * math.sin( i * 0.17 + a ) * math.cos( i * 0.05 + a ) ) for i in range( 60 )], k, 4 )
            for i in range( 6 ):
                s.box( 20 + i * 59, 166, 68 + i * 59, 218, fill=accent if s.rng.random() > 0.35 else GRID, r=4 )
        elif n == 3:   # keys
            for i in range( 8 ):
                for j in range( 5 ):
                    q = s.rng.random()
                    s.box( 14 + i * 45, 14 + j * 43, 50 + i * 45, 48 + j * 43, r=4,
                           fill=RED if q > 0.93 else ( accent if q > 0.7 else ( 20, 66, 84 ) ) )
        else:   # a plan of the decks
            for r in ( ( 20, 26, 130, 90 ), ( 136, 26, 210, 60 ), ( 136, 66, 210, 130 ), ( 216, 40, 300, 116 ), ( 306, 56, 362, 100 ) ):
                s.box( *r, fill=( 20, 66, 84 ), line=CYAN, width=2 )
            s.box( 136, 66, 210, 130, fill=( 110, 30, 24 ), line=RED, width=2 )
            s.rows( 20, 150, 364, 222, 4, accent )
        s.box( 2, 2, 381, 237, line=DIM, width=2.5, r=6 )
        s.save( "display_b%d" % ( n + 1 ), 6 )


def plot():
    """The plotting table from above; the globe that hangs over it."""
    s = Screen( 512, 512, 0, ( 5, 24, 36 ) )
    for r in ( 80, 130, 184, 244 ):
        s.ring( 256, 256, r, line=CYAN if r == 244 else DIM, width=3 if r == 244 else 2 )
    for a in range( 0, 360, 15 ):
        r0 = 226 if a % 45 else 80
        c, q = math.cos( math.radians( a ) ), math.sin( math.radians( a ) )
        s.line( [( 256 + r0 * c, 256 + r0 * q ), ( 256 + 244 * c, 256 + 244 * q )], DIM, 1.5 )
    s.d.arc( ( 150, 210, 860, 900 ), 170, 300, fill=AMBER, width=10 )
    for x, y, k in ( ( 384, 150, RED ), ( 404, 176, RED ), ( 360, 128, RED ), ( 130, 300, PALE ) ):
        s.ring( x, y, 9, fill=k )
    s.save( "display_plot", round_=True )
    im = Image.new( "RGBA", ( 512, 512 ), ( 0, 0, 0, 0 ) )
    d = ImageDraw.Draw( im )
    d.ellipse( ( 128, 128, 384, 384 ), fill=( 60, 170, 210, 70 ) )
    for a in range( -4, 5 ):
        w = 128 * math.sin( a / 5 * math.pi / 2 )
        d.arc( ( 256 - abs( w ), 128, 256 + abs( w ), 384 ), 90 if a < 0 else 270, 270 if a < 0 else 90, fill=( 130, 226, 246, 210 ), width=4 )
        y = 128 * math.sin( a / 5 * math.pi / 2 )
        half = math.sqrt( max( 0, 128 * 128 - y * y ) )
        d.arc( ( 256 - half, 256 + y - half * 0.2, 256 + half, 256 + y + half * 0.2 ), 0, 180, fill=( 130, 226, 246, 210 ), width=4 )
    d.ellipse( ( 126, 126, 386, 386 ), outline=( 200, 244, 252, 255 ), width=6 )
    d.arc( ( 36, 176, 476, 336 ), 20, 340, fill=( 250, 180, 80, 255 ), width=7 )
    for x, y in ( ( 462, 214 ), ( 448, 196 ), ( 470, 236 ) ):
        d.ellipse( ( x - 9, y - 9, x + 9, y + 9 ), fill=( 250, 80, 56, 255 ) )
    im.save( os.path.join( DECALS, "display_holo.png" ) )


def manifest():
    """The holds' manifest: can by can, sold or not."""
    s = Screen( 640, 320, 0 )
    s.text( 22, 16, "3000", PALE, 52 )
    s.rows( 180, 24, 430, 66, 2, DIM )
    s.text( 624 - 118, 24, "2 871", AMBER, 34 )
    for i in range( 24 ):
        for j in range( 8 ):
            q = s.rng.random()
            s.box( 22 + i * 25, 90 + j * 27, 42 + i * 25, 110 + j * 27, r=2,
                   fill=RED if q > 0.95 else ( AMBER if q > 0.78 else ( 34, 116, 140 ) ) )
    s.box( 3, 3, 636, 316, line=DIM, width=3, r=6 )
    s.save( "display_cargo" )


def cameras():
    """Six cameras: gangways and holds in perspective, someone in one of them."""
    s = Screen( 640, 340, 0, ( 4, 10, 14 ) )
    for i in range( 6 ):
        x, y = 12 + ( i % 3 ) * 208, 12 + ( i // 3 ) * 162
        w, h = 200, 154
        dead = i == 4
        s.box( x, y, x + w, y + h, fill=( 20, 44, 40 ) if not dead else ( 26, 26, 30 ) )
        if dead:
            for _ in range( 900 ):
                px, py = x + s.rng.random() * w, y + s.rng.random() * h
                v = s.rng.randint( 40, 170 )
                s.box( px, py, px + 3, py + 1.5, fill=( v, v, v ) )
        else:
            vx, vy = x + w * ( 0.35 + 0.3 * s.rng.random() ), y + h * 0.42
            for cx, cy in ( ( x, y ), ( x + w, y ), ( x, y + h ), ( x + w, y + h ) ):
                s.line( [( cx, cy ), ( vx + ( cx - vx ) * 0.22, vy + ( cy - vy ) * 0.22 )], ( 98, 172, 150 ), 2 )
            for f in ( 0.22, 0.4, 0.66 ):
                s.box( vx + ( x - vx ) * f, vy + ( y - vy ) * f, vx + ( x + w - vx ) * f, vy + ( y + h - vy ) * f, line=( 72, 132, 116 ), width=2 )
            if i in ( 1, 5 ):
                k = RED if i == 1 else ( 200, 226, 214 )
                s.ring( vx + 22, vy + 14, 8, fill=k )
                s.box( vx + 12, vy + 24, vx + 32, vy + 66, fill=k, r=6 )
                if i == 1:
                    s.box( vx - 2, vy - 4, vx + 46, vy + 76, line=RED, width=3 )
        s.text( x + 8, y + 6, "%02d" % ( i * 7 + 3 ), PALE, 18 )
        s.ring( x + w - 14, y + 14, 5, fill=RED if i % 2 else GREEN )
    s.save( "display_cams", 4 )


def medic():
    s = Screen( 384, 256, 24, ( 4, 26, 26 ) )
    for y0, k, amp in ( ( 66, GREEN, 42 ), ( 138, CYAN, 20 ), ( 196, AMBER, 13 ) ):
        pts = []
        for i in range( 160 ):
            t = ( i % 40 ) / 40
            v = math.exp( -( ( t - 0.4 ) * 26 ) ** 2 ) - 0.35 * math.exp( -( ( t - 0.47 ) * 22 ) ** 2 ) + 0.16 * math.exp( -( ( t - 0.68 ) * 10 ) ** 2 )
            pts.append( ( 12 + i * 1.75, y0 - amp * v ) )
        s.line( pts, k, 3.5 )
    s.text( 306, 36, "72", GREEN, 48 )
    s.text( 306, 112, "98", CYAN, 38 )
    s.text( 306, 176, "36", AMBER, 32 )
    s.box( 2, 2, 381, 253, line=DIM, width=2.5, r=6 )
    s.save( "display_med", 6 )


def body( s, x, y, h, k ):
    """A figure from the front, standing: its height h, its feet at y."""
    u = h / 100
    s.ring( x, y - 91 * u, 7.5 * u, 9 * u, fill=k )
    s.box( x - 13 * u, y - 79 * u, x + 13 * u, y - 44 * u, fill=k, r=6 * u )
    for e in ( -1, 1 ):
        s.line( [( x + e * 12 * u, y - 76 * u ), ( x + e * 19 * u, y - 58 * u ), ( x + e * 21 * u, y - 40 * u )], k, 6 * u )
        s.line( [( x + e * 6.5 * u, y - 46 * u ), ( x + e * 7.5 * u, y - 24 * u ), ( x + e * 8 * u, y - 1 * u )], k, 8 * u )


def market():
    """The Bone Market's boards: the prices of the day, the lot under the scales, the measuring stand and its dial."""
    warm, lines, low = ( 30, 17, 7 ), ( 74, 46, 20 ), ( 150, 98, 44 )
    bright = ( 255, 226, 168 )
    s = Screen( 640, 400, 0, warm )
    prices = ( ( "hand", 120, 1 ), ( "eye", 85, -1 ), ( "heart", 340, 1 ), ( "tooth", 6, 0 ), ( "bone", 45, -1 ) )
    for i, ( what, price, way ) in enumerate( prices ):
        y = 44 + i * 78
        s.line( [( 20, y + 39 ), ( 620, y + 39 )], lines, 2 )
        x = 66
        if what == "hand":
            s.box( x - 17, y - 6, x + 17, y + 28, fill=AMBER, r=7 )
            for k in range( 4 ):
                s.box( x - 17 + k * 9, y - 28 + ( k in ( 0, 3 ) ) * 6, x - 11 + k * 9, y + 4, fill=AMBER, r=3 )
            s.line( [( x + 15, y + 14 ), ( x + 28, y - 4 )], AMBER, 7 )
        elif what == "eye":
            s.ring( x, y, 32, 18, fill=PALE )
            s.ring( x, y, 14, fill=( 40, 96, 120 ) )
            s.ring( x, y, 6, fill=( 8, 12, 16 ) )
        elif what == "heart":
            s.ring( x - 12, y - 8, 14, fill=RED )
            s.ring( x + 12, y - 8, 14, fill=RED )
            s.d.polygon( [( ( x - 25 ) * 2, ( y - 2 ) * 2 ), ( ( x + 25 ) * 2, ( y - 2 ) * 2 ), ( x * 2, ( y + 28 ) * 2 )], fill=RED )
        elif what == "tooth":
            s.box( x - 17, y - 24, x + 17, y + 8, fill=PALE, r=10 )
            for e in ( -1, 1 ):
                s.d.polygon( [( ( x + e * 16 ) * 2, ( y + 2 ) * 2 ), ( ( x + e * 2 ) * 2, ( y + 2 ) * 2 ), ( ( x + e * 11 ) * 2, ( y + 28 ) * 2 )], fill=PALE )
        else:
            s.line( [( x - 20, y + 14 ), ( x + 20, y - 14 )], bright, 9 )
            for e in ( -1, 1 ):
                s.ring( x + e * 24, y - e * 10, 8, fill=bright )
                s.ring( x + e * 18, y - e * 20, 8, fill=bright )
        s.bars( 150, y - 24, 330, y + 26, 12, low, AMBER )
        s.text( 372, y - 27, str( price ), bright, 56 )
        k = GREEN if way > 0 else ( RED if way < 0 else low )
        if way:
            s.d.polygon( [( 560 * 2, ( y + way * 16 ) * 2 ), ( 604 * 2, ( y + way * 16 ) * 2 ), ( 582 * 2, ( y - way * 22 ) * 2 )], fill=k )
        else:
            s.box( 562, y - 5, 602, y + 5, fill=k )
    s.box( 3, 3, 636, 396, line=low, width=3, r=8 )
    s.save( "display_prices" )

    s = Screen( 640, 420, 40, warm )
    s.box( 24, 24, 236, 396, fill=( 44, 26, 11 ), line=low, width=2, r=6 )
    body( s, 130, 374, 320, AMBER )
    for y, x in ( ( 70, 200 ), ( 150, 206 ), ( 250, 200 ), ( 330, 196 ) ):
        s.line( [( 130, y ), ( x, y - 12 ), ( 270, y - 12 )], bright, 1.5 )
        s.rows( 276, y - 22, 420, y + 4, 2, low )
    s.text( 440, 40, "7-311", bright, 52 )
    s.text( 440, 120, "120", RED, 104 )
    s.bars( 440, 262, 612, 340, 9, low, AMBER )
    for i in range( 6 ):
        s.ring( 452 + i * 30, 372, 9, fill=AMBER if i < 4 else lines )
    s.box( 3, 3, 636, 416, line=low, width=3, r=8 )
    s.save( "display_lots" )

    s = Screen( 384, 560, 32, ( 8, 24, 24 ) )
    k, dim = ( 126, 232, 206 ), ( 40, 110, 100 )
    body( s, 168, 512, 440, dim )
    for i in range( 23 ):
        s.line( [( 20, 72 + i * 20 ), ( 20 + ( 26 if i % 5 == 0 else 14 ), 72 + i * 20 )], k, 2 )
    for y, x, value in ( ( 112, 196, "98" ), ( 206, 222, "91" ), ( 330, 248, "74" ), ( 440, 200, "88" ) ):
        s.ring( x - 26, y, 7, line=PALE, width=2.5 )
        s.line( [( x - 18, y ), ( 288, y )], PALE, 1.5 )
        s.text( 294, y - 20, value, AMBER if int( value ) < 80 else k, 38 )
    s.box( 20, 18, 250, 40, fill=dim, r=4 )
    s.box( 20, 18, 196, 40, fill=k, r=4 )
    s.box( 2, 2, 381, 557, line=dim, width=3, r=6 )
    s.save( "display_assay", 6 )

    s = Screen( 512, 512, 0, ( 8, 26, 26 ) )
    for r in ( 120, 186, 246 ):
        s.ring( 256, 256, r, line=k if r == 246 else dim, width=4 if r == 246 else 2 )
    for i in range( 72 ):
        c, q = math.cos( i * math.pi / 36 ), math.sin( i * math.pi / 36 )
        r = 206 if i % 6 == 0 else ( 222 if i % 3 == 0 else 232 )
        s.line( [( 256 + r * c, 256 + r * q ), ( 256 + 244 * c, 256 + 244 * q )], k, 3 if i % 6 == 0 else 1.5 )
    for e in ( -1, 1 ):   # where the feet go
        s.ring( 256 + e * 42, 236, 25, 44, fill=PALE )
        s.ring( 256 + e * 40, 304, 19, 24, fill=PALE )
    s.save( "display_dial", round_=True )


# --- the signs -------------------------------------------------------------------------------------------------------

def sign( role, draw, k=( 236, 232, 214 ) ):
    """A stencil: a rounded frame and a figure in it (draw: d, line, ring on 512 x 512), worn a little."""
    im = Image.new( "L", ( 512, 512 ), 0 )
    d = ImageDraw.Draw( im )
    d.rounded_rectangle( ( 14, 14, 498, 498 ), 70, outline=255, width=24 )
    draw( d )
    rng = random.Random( role )   # (by its name: drawn again it is the same)
    grain = bytes( max( 0, min( 255, int( rng.gauss( 128, 60 ) ) ) ) for _ in range( 128 * 128 ) )
    worn = Image.frombytes( "L", ( 128, 128 ), grain ).resize( ( 512, 512 ), Image.BICUBIC )
    scratch = Image.new( "L", ( 512, 512 ), 255 )
    sd = ImageDraw.Draw( scratch )
    for _ in range( 26 ):
        x, y, a, r = rng.random() * 512, rng.random() * 512, rng.random() * 6.28, 20 + rng.random() * 90
        sd.line( ( x, y, x + r * math.cos( a ), y + r * math.sin( a ) ), fill=60, width=rng.randint( 1, 4 ) )
    alpha = Image.new( "L", ( 512, 512 ) )
    a, w, c = im.load(), worn.load(), scratch.load()
    out = alpha.load()
    for y in range( 512 ):
        for x in range( 512 ):
            if a[x, y]:
                out[x, y] = int( a[x, y] * ( 0.35 if w[x, y] < 52 else 0.94 ) * c[x, y] / 255 )
    pic = Image.new( "RGBA", ( 512, 512 ), k + ( 0, ) )
    pic.putalpha( alpha )
    pic.resize( ( 256, 256 ), Image.LANCZOS ).save( os.path.join( DECALS, "sign_" + role + ".png" ) )


def poly( d, pts, fill=255 ):
    d.polygon( pts, fill=fill )


def gear( d, x, y, r, teeth=8 ):
    for i in range( teeth ):
        a = i * 2 * math.pi / teeth
        c, s = math.cos( a ), math.sin( a )
        w = r * 0.2
        poly( d, [( x + c * r * 1.28 - s * w * 0.8, y + s * r * 1.28 + c * w * 0.8 ), ( x + c * r * 1.28 + s * w * 0.8, y + s * r * 1.28 - c * w * 0.8 ),
                  ( x + c * r * 0.8 + s * w * 1.3, y + s * r * 0.8 - c * w * 1.3 ), ( x + c * r * 0.8 - s * w * 1.3, y + s * r * 0.8 + c * w * 1.3 )] )
    d.ellipse( ( x - r, y - r, x + r, y + r ), fill=255 )


def signs():
    def lock( d ):
        d.ellipse( ( 96, 96, 416, 416 ), outline=255, width=34 )
        d.rectangle( ( 200, 236, 300, 276 ), fill=255 )
        poly( d, [( 290, 186 ), ( 372, 256 ), ( 290, 326 )] )
        d.rectangle( ( 130, 236, 180, 276 ), fill=255 )

    def suit( d ):
        d.ellipse( ( 118, 92, 394, 368 ), fill=255 )
        d.rounded_rectangle( ( 160, 160, 352, 292 ), 56, fill=0 )
        d.rounded_rectangle( ( 104, 350, 408, 424 ), 30, fill=255 )

    def crate( d ):
        d.rectangle( ( 106, 156, 406, 406 ), outline=255, width=30 )
        d.line( ( 106, 156, 406, 406 ), fill=255, width=26 )
        d.line( ( 406, 156, 106, 406 ), fill=255, width=26 )
        d.rectangle( ( 86, 100, 426, 148 ), fill=255 )

    def cores( d ):
        for j in range( 3 ):
            for i in range( 3 ):
                x, y = 100 + i * 108, 92 + j * 112
                d.rounded_rectangle( ( x, y, x + 92, y + 96 ), 12, fill=255 )
                d.rounded_rectangle( ( x + 34, y + 18, x + 58, y + 78 ), 8, fill=0 )

    def hook( d ):
        d.rectangle( ( 90, 84, 422, 124 ), fill=255 )
        d.rectangle( ( 244, 124, 268, 214 ), fill=255 )
        d.arc( ( 196, 196, 316, 308 ), -90, 180, fill=255, width=28 )
        d.rectangle( ( 134, 322, 378, 432 ), fill=255 )

    def link( d ):
        d.rectangle( ( 150, 238, 362, 274 ), fill=255 )
        poly( d, [( 176, 166 ), ( 176, 346 ), ( 80, 256 )] )
        poly( d, [( 336, 166 ), ( 336, 346 ), ( 432, 256 )] )

    def leaf( d ):
        poly( d, [( 256 + 118 * math.sin( t / 30 * math.pi ), 82 + 300 * t / 30 ) for t in range( 31 )] )
        poly( d, [( 256 - 118 * math.sin( t / 30 * math.pi ), 82 + 300 * t / 30 ) for t in range( 31 )] )
        d.line( ( 256, 130, 256, 440 ), fill=0, width=16 )
        for y in ( 210, 270, 330 ):
            d.line( ( 256, y, 322, y - 52 ), fill=0, width=12 )
            d.line( ( 256, y, 190, y - 52 ), fill=0, width=12 )
        d.line( ( 256, 380, 256, 440 ), fill=255, width=22 )

    def engine( d ):
        gear( d, 256, 256, 132, 10 )
        d.ellipse( ( 168, 168, 344, 344 ), fill=0 )
        poly( d, [( 276, 176 ), ( 206, 270 ), ( 250, 270 ), ( 234, 338 ), ( 308, 240 ), ( 262, 240 )] )

    def wrench( d ):
        d.line( ( 170, 342, 330, 182 ), fill=255, width=62 )
        d.ellipse( ( 272, 88, 424, 240 ), fill=255 )
        poly( d, [( 348, 164 ), ( 372, 60 ), ( 452, 140 )], 0 )
        d.ellipse( ( 100, 292, 220, 412 ), fill=255 )
        d.ellipse( ( 134, 326, 186, 378 ), fill=0 )

    def papers( d ):
        d.rounded_rectangle( ( 128, 104, 384, 424 ), 20, fill=255 )
        d.rounded_rectangle( ( 196, 74, 316, 134 ), 14, fill=255 )
        for i in range( 5 ):
            d.rectangle( ( 164, 172 + i * 46, 300 if i % 2 else 346, 192 + i * 46 ), fill=0 )

    def ringway( d ):
        d.arc( ( 92, 92, 420, 420 ), -60, 230, fill=255, width=52 )
        poly( d, [( 238, 60 ), ( 238, 184 ), ( 350, 122 )] )
        d.ellipse( ( 214, 214, 298, 298 ), fill=255 )

    def bed( d ):
        d.rectangle( ( 84, 150, 118, 392 ), fill=255 )
        d.rounded_rectangle( ( 84, 280, 428, 340 ), 14, fill=255 )
        d.rectangle( ( 394, 320, 428, 392 ), fill=255 )
        d.ellipse( ( 134, 192, 212, 270 ), fill=255 )
        d.rounded_rectangle( ( 222, 206, 428, 270 ), 26, fill=255 )

    def medic_( d ):
        d.rounded_rectangle( ( 206, 96, 306, 416 ), 16, fill=255 )
        d.rounded_rectangle( ( 96, 206, 416, 306 ), 16, fill=255 )

    def meal( d ):
        d.rounded_rectangle( ( 318, 92, 356, 424 ), 16, fill=255 )
        poly( d, [( 318, 92 ), ( 356, 92 ), ( 398, 170 ), ( 398, 262 ), ( 356, 270 )] )
        d.rounded_rectangle( ( 156, 210, 194, 424 ), 16, fill=255 )
        for x in ( 112, 160, 208 ):
            d.rounded_rectangle( ( x, 92, x + 26, 200 ), 10, fill=255 )
        d.rounded_rectangle( ( 112, 176, 234, 236 ), 26, fill=255 )

    def pot( d ):
        d.rounded_rectangle( ( 120, 236, 392, 410 ), 34, fill=255 )
        d.rectangle( ( 76, 262, 436, 300 ), fill=255 )
        d.rounded_rectangle( ( 112, 190, 400, 222 ), 12, fill=255 )
        for x in ( 190, 256, 322 ):
            d.arc( ( x - 22, 84, x + 22, 132 ), 90, 270, fill=255, width=14 )
            d.arc( ( x - 22, 126, x + 22, 172 ), -90, 90, fill=255, width=14 )

    def target( d ):
        d.ellipse( ( 120, 120, 392, 392 ), outline=255, width=32 )
        for a, b in ( ( ( 240, 72 ), ( 272, 196 ) ), ( ( 240, 316 ), ( 272, 440 ) ), ( ( 72, 240 ), ( 196, 272 ) ), ( ( 316, 240 ), ( 440, 272 ) ) ):
            d.rectangle( a + b, fill=255 )
        d.ellipse( ( 236, 236, 276, 276 ), fill=255 )

    def shield( d ):
        poly( d, [( 256, 78 ), ( 408, 134 ), ( 396, 292 ), ( 256, 438 ), ( 116, 292 ), ( 104, 134 )] )
        d.ellipse( ( 150, 178, 362, 302 ), fill=0 )
        d.ellipse( ( 208, 192, 304, 288 ), fill=255 )
        d.ellipse( ( 236, 220, 276, 260 ), fill=0 )

    def wheel( d ):
        for i in range( 8 ):
            a = i * math.pi / 4
            c, s = math.cos( a ), math.sin( a )
            d.line( ( 256 + 40 * c, 256 + 40 * s, 256 + 184 * c, 256 + 184 * s ), fill=255, width=24 )
            d.ellipse( ( 256 + 184 * c - 20, 256 + 184 * s - 20, 256 + 184 * c + 20, 256 + 184 * s + 20 ), fill=255 )
        d.ellipse( ( 128, 128, 384, 384 ), outline=255, width=32 )
        d.ellipse( ( 208, 208, 304, 304 ), fill=255 )

    def wagon( d ):
        poly( d, [( 84, 150 ), ( 428, 150 ), ( 396, 316 ), ( 116, 316 )] )
        for x in ( 176, 336 ):
            d.ellipse( ( x - 48, 300, x + 48, 396 ), fill=255 )
            d.ellipse( ( x - 18, 330, x + 18, 366 ), fill=0 )
        d.rectangle( ( 76, 404, 436, 426 ), fill=255 )

    def shelves( d ):
        for x in ( 98, 388 ):
            d.rectangle( ( x, 88, x + 26, 428 ), fill=255 )
        for y in ( 188, 298, 404 ):
            d.rectangle( ( 98, y, 414, y + 22 ), fill=255 )
        for x, y, w, h in ( ( 142, 118, 84, 70 ), ( 256, 134, 112, 54 ), ( 142, 234, 128, 64 ), ( 296, 220, 74, 78 ), ( 142, 334, 72, 70 ), ( 236, 322, 134, 82 ) ):
            d.rectangle( ( x, y, x + w, y + h - 8 ), fill=255 )

    def awning( d ):
        poly( d, [( 130, 96 ), ( 382, 96 ), ( 436, 212 ), ( 76, 212 )] )
        for i in range( 5 ):
            d.ellipse( ( 76 + i * 72, 176, 148 + i * 72, 248 ), fill=255 )
            if i % 2:
                poly( d, [( 130 + i * 50, 108 ), ( 180 + i * 50, 108 ), ( 148 + i * 72, 208 ), ( 76 + i * 72, 208 )], 0 )
        for x in ( 100, 388 ):
            d.rectangle( ( x, 240, x + 24, 430 ), fill=255 )
        d.rectangle( ( 100, 322, 412, 360 ), fill=255 )

    def bowl( d ):
        d.chord( ( 92, 124, 420, 420 ), 0, 180, fill=255 )
        d.rectangle( ( 196, 404, 316, 432 ), fill=255 )
        d.line( ( 236, 244, 400, 82 ), fill=255, width=20 )
        d.line( ( 290, 244, 436, 118 ), fill=255, width=20 )
        for x in ( 142, 196 ):
            d.arc( ( x - 20, 92, x + 20, 156 ), 90, 270, fill=255, width=15 )
            d.arc( ( x - 20, 148, x + 20, 216 ), -90, 90, fill=255, width=15 )

    def bird( d ):
        d.ellipse( ( 148, 180, 356, 340 ), fill=255 )
        d.ellipse( ( 296, 108, 398, 210 ), fill=255 )
        poly( d, [( 384, 140 ), ( 446, 166 ), ( 386, 182 )] )
        poly( d, [( 190, 220 ), ( 66, 166 ), ( 96, 290 ), ( 200, 300 )] )
        d.ellipse( ( 338, 142, 358, 162 ), fill=0 )
        for x in ( 232, 282 ):
            d.rectangle( ( x, 330, x + 15, 402 ), fill=255 )
        d.rectangle( ( 110, 398, 402, 422 ), fill=255 )

    def drop( d ):
        d.ellipse( ( 148, 214, 364, 430 ), fill=255 )
        poly( d, [( 256, 76 ), ( 356, 276 ), ( 156, 276 )] )
        d.arc( ( 184, 250, 328, 394 ), 95, 175, fill=0, width=20 )

    def hammer( d ):
        d.line( ( 180, 420, 300, 196 ), fill=255, width=44 )
        poly( d, [( 176, 124 ), ( 356, 106 ), ( 430, 178 ), ( 404, 222 ), ( 336, 196 ), ( 188, 216 )] )
        d.rectangle( ( 88, 418, 300, 442 ), fill=255 )

    def sprout( d ):
        d.arc( ( 200, 210, 400, 480 ), 180, 250, fill=255, width=24 )
        d.rectangle( ( 190, 330, 214, 400 ), fill=255 )
        d.chord( ( 210, 100, 420, 270 ), 150, 330, fill=255 )
        d.chord( ( 84, 170, 250, 330 ), 210, 30, fill=255 )
        d.chord( ( 100, 376, 412, 500 ), 180, 360, fill=255 )
        d.rectangle( ( 84, 438, 428, 472 ), fill=0 )

    def snow( d ):
        for i in range( 6 ):
            a = i * math.pi / 3 + math.pi / 6
            c, s = math.cos( a ), math.sin( a )
            d.line( ( 256, 256, 256 + 176 * c, 256 + 176 * s ), fill=255, width=26 )
            for r, w in ( ( 86, 52 ), ( 132, 40 ) ):
                for e in ( -0.9, 0.9 ):
                    d.line( ( 256 + r * c, 256 + r * s, 256 + r * c + w * math.cos( a + e ), 256 + r * s + w * math.sin( a + e ) ), fill=255, width=20 )

    def measure( d ):
        d.ellipse( ( 214, 88, 282, 160 ), fill=255 )
        d.rounded_rectangle( ( 196, 172, 300, 300 ), 24, fill=255 )
        for x in ( 200, 254 ):
            d.rounded_rectangle( ( x, 280, x + 42, 422 ), 14, fill=255 )
        d.rectangle( ( 366, 84, 388, 428 ), fill=255 )
        for i in range( 8 ):
            d.rectangle( ( 366 - ( 40 if i % 2 == 0 else 22 ), 84 + i * 47, 368, 98 + i * 47 ), fill=255 )
        d.rectangle( ( 118, 84, 340, 100 ), fill=255 )

    def guard( d ):
        poly( d, [( 256, 78 ), ( 404, 128 ), ( 396, 296 ), ( 256, 438 ), ( 116, 296 ), ( 108, 128 )] )
        d.rectangle( ( 176, 164, 336, 214 ), fill=0 )
        for i in range( 3 ):
            poly( d, [( 176 + i * 58, 312 ), ( 208 + i * 58, 312 ), ( 240 + i * 58, 262 ), ( 208 + i * 58, 262 )], 0 )

    def scales( d ):
        d.rectangle( ( 244, 96, 268, 410 ), fill=255 )
        d.rectangle( ( 172, 404, 340, 434 ), fill=255 )
        d.line( ( 104, 176, 408, 128 ), fill=255, width=24 )
        d.ellipse( ( 232, 78, 280, 126 ), fill=255 )
        for x, y in ( ( 112, 176 ), ( 400, 130 ) ):
            d.line( ( x, y, x - 50, y + 124 ), fill=255, width=10 )
            d.line( ( x, y, x + 50, y + 124 ), fill=255, width=10 )
            d.chord( ( x - 66, y + 70, x + 66, y + 178 ), 0, 180, fill=255 )

    cream, ochre = ( 236, 218, 176 ), ( 240, 176, 72 )
    for role, draw, k in ( ( "umschlag", wagon, cream ), ( "lager", shelves, cream ), ( "marktgasse", awning, ochre ),
                           ( "garkueche", bowl, ( 236, 128, 72 ) ), ( "hinterhof", bird, cream ), ( "pumpenraum", drop, ( 112, 206, 196 ) ),
                           ( "werkstatt", hammer, ochre ), ( "anbau", sprout, ( 150, 206, 112 ) ), ( "kuehlraum", snow, ( 158, 208, 236 ) ),
                           ( "schaetzstube", measure, cream ), ( "wachstube", guard, ( 232, 104, 78 ) ), ( "taxatorhalle", scales, ochre ) ):
        sign( role, draw, k )

    for role, draw, k in ( ( "schleuse", lock, None ), ( "ausruestung", suit, None ), ( "laderaum", crate, None ),
                           ( "kernlager", cores, None ), ( "umschlagraum", hook, None ), ( "verbindung", link, None ),
                           ( "lebenserhaltung", leaf, ( 128, 214, 132 ) ), ( "maschinenraum", engine, ( 240, 186, 78 ) ),
                           ( "bordwerkstatt", wrench, None ), ( "frachtbuero", papers, None ), ( "ringgang", ringway, None ),
                           ( "kabine", bed, None ), ( "krankenstation", medic_, ( 128, 214, 132 ) ), ( "messe", meal, None ),
                           ( "kombuese", pot, None ), ( "waffenkammer", target, ( 232, 104, 78 ) ),
                           ( "bordwache", shield, ( 232, 104, 78 ) ), ( "bruecke", wheel, ( 240, 186, 78 ) ) ):
        sign( role, draw, *( ( k, ) if k else () ) )


GLOW = { "display_plot": 1.5, "display_holo": 2.2, "display_nav": 1.7, "display_ship": 1.5, "display_scan": 1.6, "display_lots": 1.6, "display_dial": 1.1 }


def lines():
    """Their entries in decals.txt (no group: nothing scatters them; the pieces and the doors call them by name)."""
    out = []
    for name in sorted( n[:-4] for n in os.listdir( DECALS ) if n.endswith( ".png" ) and n.startswith( ( "display_", "sign_" ) ) ):
        w, h = Image.open( os.path.join( DECALS, name + ".png" ) ).size
        shines = name.startswith( "display_" )
        out.append( "decal %s floor 1.00 %.3f 1.60 %.2f %.1f a 0.60 0.60 0.60" %
                    ( name, h / w, 0.25 if shines else 0.7, GLOW.get( name, 1.4 ) if shines else 0.0 ) )
    return out


def main():
    main_nav()
    main_ship()
    main_scan()
    boards()
    plot()
    manifest()
    cameras()
    medic()
    market()
    signs()
    path = os.path.join( DECALS, "decals.txt" )
    with open( path, encoding="utf-8" ) as f:
        old = [l for l in f.read().splitlines() if not l.startswith( ( "decal display_", "decal sign_" ) )]
    with open( path, "w", encoding="utf-8", newline="\n" ) as f:
        f.write( "\n".join( old + lines() ) + "\n" )
    print( len( lines() ), "screens and signs" )


if __name__ == "__main__":
    main()
