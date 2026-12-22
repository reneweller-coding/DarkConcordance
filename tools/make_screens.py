"""The ship's and the market's screens and the pictograms at their doors, drawn (Pillow, no picture model).

Screens:  assets/textures/decals/display_<what>.png, glowing by their own picture: the bridge's main screens, the watch
          stations' boards, the plotting table and the picture that hangs over it, the cargo office's manifest, the
          guards' cameras, the sickbay's monitor; the market's prices, the Taxator's lots, the measuring stand; the ark's
          promised world, its watch's strokes, its sleepers; the clock scratched into a cell's wall; the Concession's
          bill, Velm's bulkheads. No words in them, only figures and marks: they are the same in every language.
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


def places():
    """The ark's board of the world it was sent to, the strokes of its watch, its sleepers; the clock in the Dungeon's
    wall; the Concession's bill, clean and struck out; the bulkheads of Velm."""
    s = Screen( 640, 320, 0, ( 16, 44, 40 ) )
    sea, land = ( 62, 140, 170 ), ( 126, 190, 96 )
    s.ring( 70, 62, 34, fill=( 250, 204, 92 ) )
    for i in range( 12 ):
        a = i * math.pi / 6
        s.line( [( 70 + 44 * math.cos( a ), 62 + 44 * math.sin( a ) ), ( 70 + 60 * math.cos( a ), 62 + 60 * math.sin( a ) )], ( 250, 204, 92 ), 4 )
    s.ring( 330, 170, 122, fill=sea )
    for x, y, rx, ry in ( ( 292, 118, 52, 30 ), ( 270, 146, 34, 34 ), ( 372, 150, 40, 48 ), ( 394, 186, 30, 26 ), ( 306, 238, 56, 22 ), ( 340, 100, 26, 14 ) ):
        s.ring( x, y, rx, ry, fill=land )
    s.ring( 330, 62, 34, 10, fill=PALE )
    s.ring( 330, 170, 122, line=PALE, width=3 )
    for x, y, r in ( ( 512, 88, 20 ), ( 560, 220, 13 ) ):
        s.ring( x, y, r, fill=( 206, 200, 186 ) )
    s.ring( 330, 170, 226, 96, line=( 96, 140, 128 ), width=1.5 )
    for i in range( 14 ):   # the way there, dashed, a little ship at its end
        s.line( [( 30 + i * 14, 296 - i * 6 ), ( 38 + i * 14, 292 - i * 6 )], PALE, 4 )
    s.d.polygon( [( 470, 408 ), ( 424, 408 ), ( 430, 444 )], fill=AMBER )
    for x in ( 520, 566 ):   # a house, a tree
        if x == 520:
            s.box( 500, 262, 540, 296, fill=( 236, 206, 160 ) )
            s.d.polygon( [( 984, 524 ), ( 1096, 524 ), ( 1040, 476 )], fill=RED )
        else:
            s.box( 572, 270, 580, 296, fill=( 150, 104, 66 ) )
            s.ring( 576, 258, 22, 20, fill=land )
    s.box( 3, 3, 636, 316, line=( 150, 116, 76 ), width=4, r=4 )
    s.save( "display_world", 4 )

    s = Screen( 696, 320, 0, ( 10, 18, 28 ) )
    for n in range( 140 ):   # seven hundred years, five to a bundle
        x, y = 24 + ( n % 20 ) * 33, 24 + ( n // 20 ) * 40
        k = AMBER if n == 139 else ( ( 170, 206, 222 ) if n % 20 < 19 or n > 100 else PALE )
        for i in range( 4 ):
            s.line( [( x + i * 6 + s.rng.random() * 2, y + s.rng.random() * 3 ), ( x + i * 6 + s.rng.random() * 2, y + 24 + s.rng.random() * 3 )], k, 2 )
        s.line( [( x - 3, y + 19 ), ( x + 22, y + 6 )], k, 2 )
    s.box( 3, 3, 692, 316, line=DIM, width=3, r=6 )
    s.save( "display_tally" )

    s = Screen( 640, 420, 0, ( 5, 14, 26 ) )
    s.text( 26, 18, "77 789", PALE, 62 )
    s.text( 470, 30, "-2 211", RED, 40 )
    for i in range( 40 ):
        for j in range( 20 ):
            q, dark = s.rng.random(), i > 33 - j * 0.35 and j > 4
            k = RED if q > 0.985 else ( ( 28, 40, 54 ) if q < ( 0.6 if dark else 0.03 ) else ( ( 70, 160, 220 ) if q > 0.4 else ( 48, 118, 180 ) ) )
            s.box( 26 + i * 14.8, 104 + j * 15, 36 + i * 14.8, 114 + j * 15, fill=k, r=3 )
    s.box( 3, 3, 636, 416, line=DIM, width=3, r=8 )
    s.save( "display_sleep" )

    s = Screen( 384, 392, 0, ( 62, 66, 72 ) )
    chalk = ( 214, 214, 204 )
    def scratch( pts, w=2.5 ):
        for _ in range( 3 ):
            s.line( [( x + s.rng.uniform( -1.6, 1.6 ), y + s.rng.uniform( -1.6, 1.6 ) ) for x, y in pts], chalk, w * s.rng.uniform( 0.3, 0.9 ) )
    scratch( [( 192 + 92 * math.cos( a / 20 * math.pi ), 108 + 90 * math.sin( a / 20 * math.pi ) ) for a in range( 42 )], 4 )
    for i in range( 12 ):
        a = i * math.pi / 6
        r = 66 if i % 3 == 0 else 76
        scratch( [( 192 + r * math.cos( a ), 108 + r * math.sin( a ) ), ( 192 + 88 * math.cos( a ), 108 + 88 * math.sin( a ) )], 3.5 )
    scratch( [( 192, 108 ), ( 192, 52 )], 5 )
    scratch( [( 192, 108 ), ( 230, 128 )], 6 )
    for n in range( 9 * 11 ):   # nine years: a row for each
        x, y = 22 + ( n % 11 ) * 31.5, 214 + ( n // 11 ) * 19
        for i in range( 4 ):
            s.line( [( x + i * 5 + s.rng.random() * 2, y ), ( x + i * 5 + s.rng.random() * 2, y + 13 )], chalk, 1.3 )
        s.line( [( x - 2, y + 11 ), ( x + 18, y + 2 )], chalk, 1.3 )
    s.save( "display_scratch", 2 )

    s = Screen( 640, 384, 0, ( 16, 20, 18 ) )   # the register: a line for each core, what is sold in red
    s.text( 24, 14, "3 041", ( 255, 222, 160 ), 46 )
    s.rows( 200, 24, 460, 54, 2, ( 92, 84, 60 ) )
    s.text( 520, 22, "-2 118", RED, 30 )
    for i in range( 15 ):
        y = 78 + i * 20
        for x0 in ( 24, 336 ):
            sold, her = s.rng.random() < 0.6, x0 == 24 and i == 8
            if her:
                s.box( x0 - 6, y - 4, x0 + 286, y + 15, fill=( 96, 62, 16 ), line=AMBER, width=2, r=3 )
            k = ( 255, 226, 168 ) if her else ( ( 150, 142, 112 ) if not sold else ( 96, 88, 70 ) )
            x = x0
            for _ in range( 3 ):
                long = s.rng.randint( 26, 66 )
                s.box( x, y, x + long, y + 9, fill=k )
                x += long + 8
            s.ring( x0 + 262, y + 5, 6, fill=RED if sold or her else GREEN )
    s.box( 3, 3, 636, 380, line=( 120, 92, 44 ), width=3, r=6 )
    s.save( "display_register" )

    for name in ( "offer", "offerno" ):
        s = Screen( 352, 512, 0, ( 20, 66, 128 ) )
        for i in range( 40 ):
            s.box( 0, i * 8, 352, i * 8 + 8, fill=( 20 + i * 4, 66 + i * 3, 128 + i * 2 ) )
        s.ring( 176, 600, 330, 300, fill=( 92, 168, 104 ) )
        s.ring( 262, 96, 44, fill=( 255, 224, 140 ) )
        for x, h in ( ( 52, 74 ), ( 112, 104 ) ):
            s.box( x, 330 - h, x + 44, 344, fill=( 236, 236, 230 ) )
            for y in range( int( 340 - h ), 330, 20 ):
                s.box( x + 8, y, x + 18, y + 10, fill=( 90, 140, 180 ) )
                s.box( x + 26, y, x + 36, y + 10, fill=( 90, 140, 180 ) )
        for x, h, k in ( ( 188, 178, ( 250, 250, 246 ) ), ( 246, 160, ( 250, 214, 150 ) ), ( 290, 96, ( 250, 250, 246 ) ) ):
            body( s, x, 440, h, k )
        s.ring( 206, 250, 96, 26, line=PALE, width=7 )   # the ring they copy one in
        s.d.polygon( [( 44 * 2, 160 * 2 ), ( 130 * 2, 126 * 2 ), ( 120 * 2, 146 * 2 ), ( 66 * 2, 182 * 2 )], fill=( 246, 246, 242 ) )
        s.box( 0, 456, 352, 512, fill=( 16, 40, 84 ) )
        s.d.polygon( [( 44 * 2, 468 * 2 ), ( 60 * 2, 484 * 2 ), ( 44 * 2, 500 * 2 ), ( 28 * 2, 484 * 2 )], fill=( 246, 190, 76 ) )
        for i in range( 6 ):
            s.box( 78 + i * 42, 474, 112 + i * 42 - ( i % 3 ) * 6, 494, fill=PALE )
        if name == "offerno":
            for a, b in ( ( ( 34, 84 ), ( 322, 430 ) ), ( ( 318, 92 ), ( 40, 424 ) ) ):
                for _ in range( 7 ):
                    o = s.rng.uniform( -9, 9 )
                    s.line( [( a[0] + o, a[1] ), ( ( a[0] + b[0] ) / 2 + s.rng.uniform( -7, 7 ), ( a[1] + b[1] ) / 2 ), ( b[0] + o, b[1] )], ( 244, 240, 226 ), 3.4 )
        s.save( "display_" + name, 2 )

    s = Screen( 672, 320, 28, ( 6, 20, 16 ) )
    dead = { 2, 3, 5, 8, 9, 10, 12, 15, 17, 18, 20, 21, 23, 25, 26, 28, 30 }
    n = 0
    for k, ( x, y, count ) in enumerate( ( ( 118, 112, 11 ), ( 326, 112, 11 ), ( 222, 226, 9 ) ) ):   # three drums from above
        s.ring( x, y, 84 if k < 2 else 70, line=( 34, 92, 70 ), width=16 )
        s.ring( x, y, 40, line=( 34, 92, 70 ), width=3 )
        for i in range( count ):
            a = i * 2 * math.pi / count - 1.2
            r = 76 if k < 2 else 62
            s.ring( x + r * math.cos( a ), y + r * math.sin( a ), 12, fill=RED if n in dead else GREEN )
            n += 1
    s.box( 440, 24, 648, 160, fill=( 10, 34, 26 ), line=( 34, 92, 70 ), width=2, r=6 )
    s.text( 458, 32, "14", GREEN, 92 )
    s.text( 562, 72, "/31", PALE, 48 )
    s.bars( 440, 190, 648, 296, 11, RED, AMBER )
    s.box( 3, 3, 668, 316, line=( 34, 92, 70 ), width=3, r=6 )
    s.save( "display_bulkheads" )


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


def more_signs():
    """The ark's, the core bank's, the Dungeon's and besieged Velm's doors."""
    def turned( pts, a, x=256, y=256 ):
        c, s = math.cos( a ), math.sin( a )
        return [( x + ( px - x ) * c - ( py - y ) * s, y + ( px - x ) * s + ( py - y ) * c ) for px, py in pts]

    # The ark.
    def capsule( d ):
        d.rounded_rectangle( ( 120, 84, 306, 428 ), 92, outline=255, width=26 )
        d.ellipse( ( 180, 140, 246, 206 ), fill=255 )
        d.rounded_rectangle( ( 170, 218, 256, 380 ), 36, fill=255 )
        d.ellipse( ( 318, 90, 434, 206 ), fill=255 )
        d.ellipse( ( 290, 74, 396, 180 ), fill=0 )

    def coldtank( d ):
        d.rounded_rectangle( ( 84, 150, 300, 380 ), 60, outline=255, width=28 )
        d.rectangle( ( 120, 390, 150, 430 ), fill=255 )
        d.rectangle( ( 234, 390, 264, 430 ), fill=255 )
        for i in range( 3 ):
            a = i * math.pi / 3
            c, s = 64 * math.cos( a ), 64 * math.sin( a )
            d.line( ( 192 - c, 265 - s, 192 + c, 265 + s ), fill=255, width=18 )
        d.line( ( 300, 220, 420, 220, 420, 90 ), fill=255, width=26, joint="curve" )

    def sunrise( d ):
        d.pieslice( ( 146, 190, 366, 410 ), 180, 360, fill=255 )
        d.rectangle( ( 80, 316, 432, 346 ), fill=255 )
        d.rectangle( ( 140, 374, 372, 398 ), fill=255 )
        for i in range( 7 ):
            a = math.pi + i * math.pi / 6
            d.line( ( 256 + 134 * math.cos( a ), 300 + 134 * math.sin( a ), 256 + 188 * math.cos( a ), 300 + 188 * math.sin( a ) ), fill=255, width=22 )

    def bear( d ):
        for x in ( 160, 352 ):
            d.ellipse( ( x - 58, 96, x + 58, 212 ), fill=255 )
            d.ellipse( ( x - 26, 128, x + 26, 180 ), fill=0 )
        d.ellipse( ( 118, 130, 394, 420 ), fill=255 )
        for x in ( 204, 308 ):
            d.ellipse( ( x - 17, 218, x + 17, 252 ), fill=0 )
        d.ellipse( ( 196, 282, 316, 384 ), fill=0 )
        d.ellipse( ( 230, 296, 282, 332 ), fill=255 )
        d.line( ( 256, 330, 256, 360 ), fill=255, width=10 )

    def eye( d ):
        poly( d, [( 76 + i * 12, 256 - 116 * math.sin( i / 30 * math.pi ) ) for i in range( 31 )] + [( 436 - i * 12, 256 + 116 * math.sin( i / 30 * math.pi ) ) for i in range( 31 )] )
        d.ellipse( ( 176, 176, 336, 336 ), fill=0 )
        d.ellipse( ( 206, 206, 306, 306 ), fill=255 )
        for i in range( 5 ):
            d.line( ( 160 + i * 48, 116 - 14 * ( 2 - abs( i - 2 ) ), 160 + i * 48, 78 - 14 * ( 2 - abs( i - 2 ) ) ), fill=255, width=16 )

    def rover( d ):
        poly( d, [( 86, 296 ), ( 86, 220 ), ( 250, 220 ), ( 284, 130 ), ( 398, 130 ), ( 430, 222 ), ( 430, 296 )] )
        poly( d, [( 306, 156 ), ( 384, 156 ), ( 404, 216 ), ( 286, 216 )], 0 )
        for x in ( 136, 256, 376 ):
            d.ellipse( ( x - 54, 276, x + 54, 384 ), fill=0 )
            d.ellipse( ( x - 44, 286, x + 44, 374 ), fill=255 )
            d.ellipse( ( x - 15, 315, x + 15, 345 ), fill=0 )
        d.rectangle( ( 104, 160, 230, 208 ), fill=255 )
        d.rectangle( ( 76, 394, 436, 414 ), fill=255 )

    def ear( d ):
        d.line( ( 256, 436, 256, 150 ), fill=255, width=20 )
        for i in range( 5 ):
            y = 150 + i * 48
            for e in ( -1, 1 ):
                poly( d, [( 256 + e * 12, y + 44 ), ( 256 + e * 30, y - 4 ), ( 256 + e * 76, y - 36 ), ( 256 + e * 66, y + 18 )] )
        poly( d, [( 256, 74 ), ( 280, 124 ), ( 256, 168 ), ( 232, 124 )] )

    def book( d ):
        for e in ( -1, 1 ):
            poly( d, [( 256 + e * 10, 148 ), ( 256 + e * 90, 118 ), ( 256 + e * 178, 132 ), ( 256 + e * 178, 372 ), ( 256 + e * 90, 358 ), ( 256 + e * 10, 390 )] )
            for i in range( 4 ):
                d.line( ( 256 + e * 40, 192 + i * 44, 256 + e * 148, 172 + i * 44 ), fill=0, width=14 )

    def plaque( d ):
        d.rounded_rectangle( ( 112, 92, 400, 420 ), 22, outline=255, width=26 )
        star = [( 256 + ( 74 if i % 2 == 0 else 31 ) * math.sin( i * math.pi / 5 ), 206 - ( 74 if i % 2 == 0 else 31 ) * math.cos( i * math.pi / 5 ) ) for i in range( 10 )]
        poly( d, star )
        for i in range( 3 ):
            d.rectangle( ( 164, 306 + i * 30, 348, 320 + i * 30 ), fill=255 )

    def cut( d ):
        d.arc( ( 96, 96, 416, 416 ), 20, 300, fill=255, width=34 )
        for i in range( 8 ):
            a = i * math.pi / 4 + 0.2
            poly( d, [( 394 + 24 * math.cos( a - 0.5 ), 148 + 24 * math.sin( a - 0.5 ) ), ( 394 + 74 * math.cos( a ), 148 + 74 * math.sin( a ) ), ( 394 + 24 * math.cos( a + 0.5 ), 148 + 24 * math.sin( a + 0.5 ) )] )
        d.ellipse( ( 366, 120, 422, 176 ), fill=255 )
        d.ellipse( ( 206, 190, 256, 240 ), fill=255 )
        d.rounded_rectangle( ( 190, 250, 272, 356 ), 24, fill=255 )

    def roundgate( d ):
        d.ellipse( ( 84, 84, 428, 428 ), outline=255, width=30 )
        d.ellipse( ( 132, 132, 380, 380 ), fill=255 )
        d.rectangle( ( 246, 120, 266, 392 ), fill=0 )
        for e in ( -1, 1 ):
            d.rounded_rectangle( ( 256 + e * 62 - 14, 200, 256 + e * 62 + 14, 312 ), 12, fill=0 )

    # The core bank.
    def coins( d ):
        for x, n in ( ( 156, 3 ), ( 282, 5 ), ( 380, 2 ) ):
            for i in range( n ):
                y = 392 - i * 54
                d.ellipse( ( x - 66, y - 30, x + 66, y + 30 ), fill=0 )
                d.ellipse( ( x - 60, y - 25, x + 60, y + 25 ), fill=255 )
                d.rectangle( ( x - 60, y - 2, x + 60, y + 14 ), fill=255 )

    def chair( d ):
        d.rounded_rectangle( ( 144, 84, 182, 430 ), 12, fill=255 )
        d.rounded_rectangle( ( 144, 254, 366, 300 ), 12, fill=255 )
        d.rectangle( ( 330, 290, 366, 430 ), fill=255 )
        d.ellipse( ( 262, 84, 402, 224 ), outline=255, width=20 )
        d.line( ( 332, 154, 332, 112 ), fill=255, width=14 )
        d.line( ( 332, 154, 364, 166 ), fill=255, width=14 )

    def onecore( d ):
        d.rounded_rectangle( ( 196, 176, 316, 420 ), 26, fill=255 )
        for y in ( 226, 282, 338 ):
            d.rectangle( ( 196, y, 316, y + 16 ), fill=0 )
        for i in range( 7 ):
            a = math.pi + i * math.pi / 6
            d.line( ( 256 + 66 * math.cos( a ), 168 + 66 * math.sin( a ), 256 + 112 * math.cos( a ), 168 + 112 * math.sin( a ) ), fill=255, width=18 )
        d.ellipse( ( 224, 124, 288, 188 ), fill=255 )

    def hanger( d ):
        d.arc( ( 222, 66, 290, 134 ), 150, 90, fill=255, width=18 )
        d.line( ( 256, 132, 256, 160 ), fill=255, width=16 )
        d.line( ( 256, 158, 120, 236 ), fill=255, width=22 )
        d.line( ( 256, 158, 392, 236 ), fill=255, width=22 )
        d.rounded_rectangle( ( 168, 226, 344, 352 ), 26, fill=255 )
        d.rectangle( ( 188, 340, 240, 438 ), fill=255 )
        d.rectangle( ( 272, 340, 324, 438 ), fill=255 )
        for x in ( 122, 348 ):
            d.rounded_rectangle( ( x, 226, x + 40, 344 ), 16, fill=255 )

    def head( d ):
        d.ellipse( ( 116, 84, 376, 344 ), fill=255 )
        poly( d, [( 196, 300 ), ( 340, 300 ), ( 340, 432 ), ( 196, 432 )] )
        poly( d, [( 120, 214 ), ( 84, 282 ), ( 130, 292 ), ( 136, 340 ), ( 220, 350 )] )
        d.rounded_rectangle( ( 210, 150, 318, 258 ), 10, fill=0 )
        d.rounded_rectangle( ( 236, 176, 292, 232 ), 6, fill=255 )
        for i in range( 3 ):
            d.rectangle( ( 226 + i * 30, 132, 238 + i * 30, 152 ), fill=0 )
            d.rectangle( ( 226 + i * 30, 256, 238 + i * 30, 276 ), fill=0 )

    def safe( d ):
        d.rounded_rectangle( ( 84, 84, 428, 400 ), 28, outline=255, width=30 )
        for x in ( 120, 350 ):
            d.rectangle( ( x, 400, x + 42, 432 ), fill=255 )
        d.ellipse( ( 164, 150, 348, 334 ), outline=255, width=24 )
        for i in range( 5 ):
            a = i * 2 * math.pi / 5 - math.pi / 2
            d.line( ( 256, 242, 256 + 110 * math.cos( a ), 242 + 110 * math.sin( a ) ), fill=255, width=20 )
        d.ellipse( ( 226, 212, 286, 272 ), fill=255 )

    def counter( d ):
        d.rounded_rectangle( ( 72, 156, 440, 356 ), 24, outline=255, width=24 )
        f = font( 150 )
        for i, n in enumerate( "073" ):
            d.text( ( 150 + i * 106, 258 ), n, font=f, fill=255, anchor="mm" )
            if i:
                d.rectangle( ( 91 + i * 106, 176, 101 + i * 106, 336 ), fill=255 )

    def cards( d ):
        for i in range( 3 ):
            d.rectangle( ( 126 + i * 16, 92 + i * 44, 386 - i * 0, 240 + i * 30 ), fill=0 )
            d.rounded_rectangle( ( 130 + i * 6, 96 + i * 44, 382 - i * 6, 250 + i * 30 ), 10, fill=255 )
            d.rectangle( ( 160, 116 + i * 44, 250, 128 + i * 44 ), fill=0 )
        d.rectangle( ( 78, 250, 434, 424 ), fill=0 )
        d.rounded_rectangle( ( 88, 262, 424, 420 ), 14, fill=255 )
        d.rounded_rectangle( ( 196, 306, 316, 346 ), 10, fill=0 )

    def hourglass( d ):
        for y in ( 84, 396 ):
            d.rectangle( ( 124, y, 388, y + 32 ), fill=255 )
        poly( d, [( 152, 126 ), ( 360, 126 ), ( 276, 256 ), ( 360, 386 ), ( 152, 386 ), ( 236, 256 )] )
        poly( d, [( 190, 146 ), ( 322, 146 ), ( 300, 184 ), ( 212, 184 )], 0 )
        poly( d, [( 256, 268 ), ( 300, 336 ), ( 212, 336 )], 0 )

    def bin_( d ):
        d.rectangle( ( 112, 130, 400, 166 ), fill=255 )
        d.rounded_rectangle( ( 206, 92, 306, 140 ), 14, outline=255, width=20 )
        poly( d, [( 136, 184 ), ( 376, 184 ), ( 352, 430 ), ( 160, 430 )] )
        for x in ( 204, 256, 308 ):
            d.line( ( x, 216, x + ( 256 - x ) * 0.1, 400 ), fill=0, width=16 )

    def bell( d ):
        d.pieslice( ( 116, 140, 396, 480 ), 180, 360, fill=255 )
        d.rectangle( ( 88, 322, 424, 366 ), fill=255 )
        d.ellipse( ( 226, 96, 286, 156 ), fill=255 )
        d.rectangle( ( 120, 384, 392, 412 ), fill=255 )
        for e in ( -1, 1 ):
            d.line( ( 256 + e * 122, 142, 256 + e * 160, 100 ), fill=255, width=18 )

    def seven( d ):
        for i in range( 7 ):
            a = i * 2 * math.pi / 7 - math.pi / 2
            x, y = 256 + 142 * math.cos( a ), 262 + 142 * math.sin( a )
            d.line( ( 256, 262, x, y ), fill=255, width=14 )
            d.ellipse( ( x - 42, y - 42, x + 42, y + 42 ), fill=255 )
        d.ellipse( ( 222, 228, 290, 296 ), fill=255 )

    # The Dungeon.
    def cuffs( d ):
        for x, y in ( ( 170, 300 ), ( 342, 300 ) ):
            d.ellipse( ( x - 92, y - 92, x + 92, y + 92 ), outline=255, width=34 )
            d.rounded_rectangle( ( x - 34, y - 132, x + 34, y - 74 ), 8, fill=255 )
        for i in range( 3 ):
            d.ellipse( ( 196 + i * 42, 108, 238 + i * 42, 150 ), outline=255, width=13 )

    def shade( d ):
        for i in range( 12 ):
            a = i * math.pi / 6
            if math.cos( a ) < 0.3:
                d.line( ( 256 + 128 * math.cos( a ), 256 + 128 * math.sin( a ), 256 + 184 * math.cos( a ), 256 + 184 * math.sin( a ) ), fill=255, width=22 )
        d.ellipse( ( 152, 152, 360, 360 ), fill=255 )
        d.rectangle( ( 274, 80, 440, 440 ), fill=0 )
        d.rectangle( ( 286, 84, 318, 428 ), fill=255 )
        for i in range( 4 ):
            d.line( ( 340, 124 + i * 76, 420, 164 + i * 76 ), fill=255, width=16 )

    def finger( d ):
        for i in range( 5 ):
            r = 40 + i * 32
            d.arc( ( 256 - r, 250 - r * 1.12, 256 + r, 250 + r * 1.12 ), 170 + i * 6, 10 - i * 4, fill=255, width=17 )
            d.line( ( 256 - r + 8, 262, 256 - r + 16 - i * 3, 330 + 16 * ( 4 - i ) ), fill=255, width=17 )
            d.line( ( 256 + r - 8, 262, 256 + r - 14 + i * 2, 366 + 14 * ( 3 - i ) ), fill=255, width=17 )
        d.line( ( 256, 246, 254, 420 ), fill=255, width=17 )

    def case( d ):
        d.rounded_rectangle( ( 92, 176, 420, 406 ), 28, fill=255 )
        d.rounded_rectangle( ( 194, 114, 318, 196 ), 22, outline=255, width=24 )
        for x in ( 150, 338 ):
            d.rectangle( ( x, 176, x + 22, 406 ), fill=0 )
        d.rectangle( ( 222, 268, 290, 312 ), fill=0 )

    def bars( d ):
        for y in ( 92, 392 ):
            d.rectangle( ( 88, y, 424, y + 28 ), fill=255 )
        for i in range( 5 ):
            d.rectangle( ( 104 + i * 70, 92, 128 + i * 70, 420 ), fill=255 )
        d.ellipse( ( 206, 168, 306, 268 ), fill=255 )
        d.chord( ( 156, 282, 356, 470 ), 180, 360, fill=255 )

    def tower( d ):
        poly( d, [( 206, 220 ), ( 306, 220 ), ( 338, 430 ), ( 174, 430 )] )
        d.rectangle( ( 160, 128, 352, 226 ), fill=255 )
        d.rectangle( ( 184, 150, 328, 194 ), fill=0 )
        poly( d, [( 140, 128 ), ( 372, 128 ), ( 256, 72 )] )
        for e in ( -1, 1 ):
            poly( d, [( 256 + e * 104, 166 ), ( 256 + e * 104, 180 ), ( 256 + e * 184, 224 ), ( 256 + e * 184, 126 )] )

    def tray( d ):
        d.rounded_rectangle( ( 84, 286, 428, 326 ), 18, fill=255 )
        d.chord( ( 156, 142, 340, 420 ), 180, 360, fill=255 )
        d.rectangle( ( 100, 270, 412, 288 ), fill=0 )
        d.ellipse( ( 236, 112, 260, 140 ), fill=255 )
        for y in ( 366, 408 ):
            d.rectangle( ( 84, y, 428, y + 16 ), fill=255 )

    def lampcone( d ):
        d.rectangle( ( 248, 72, 264, 130 ), fill=255 )
        poly( d, [( 214, 128 ), ( 298, 128 ), ( 336, 200 ), ( 176, 200 )] )
        for e in ( -1.0, -0.5, 0.0, 0.5, 1.0 ):
            d.line( ( 256 + e * 66, 222, 256 + e * 138, 336 ), fill=255, width=13 )
        d.rectangle( ( 104, 356, 408, 388 ), fill=255 )
        for x in ( 136, 352 ):
            d.rectangle( ( x, 388, x + 24, 436 ), fill=255 )

    def slit( d ):
        d.rounded_rectangle( ( 132, 76, 380, 436 ), 16, fill=255 )
        d.rounded_rectangle( ( 184, 150, 328, 196 ), 8, fill=0 )
        for x in ( 226, 278 ):
            d.ellipse( ( x - 13, 162, x + 13, 186 ), fill=255 )
        d.rectangle( ( 196, 330, 316, 362 ), fill=0 )

    def rounds( d ):
        d.arc( ( 84, 84, 428, 428 ), -40, 250, fill=255, width=24 )
        poly( d, [( 186, 66 ), ( 186, 148 ), ( 108, 118 )] )
        for x, y in ( ( 208, 200 ), ( 302, 262 ) ):
            d.ellipse( ( x - 28, y - 56, x + 28, y + 34 ), fill=255 )
            d.ellipse( ( x - 22, y + 44, x + 22, y + 88 ), fill=255 )

    def heatshield( d ):
        for i in range( 10 ):
            a = i * math.pi / 5
            d.line( ( 150 + 72 * math.cos( a ), 256 + 72 * math.sin( a ), 150 + 104 * math.cos( a ), 256 + 104 * math.sin( a ) ), fill=255, width=16 )
        d.ellipse( ( 94, 200, 206, 312 ), fill=255 )
        d.arc( ( 130, 72, 340, 440 ), -66, 66, fill=255, width=34 )
        d.rounded_rectangle( ( 366, 218, 432, 294 ), 14, fill=255 )

    def nought( d ):
        poly( d, [( 256, 76 ), ( 420, 156 ), ( 420, 346 ), ( 256, 436 ), ( 92, 346 ), ( 92, 156 )] )
        poly( d, [( 256, 106 ), ( 394, 172 ), ( 394, 332 ), ( 256, 406 ), ( 118, 332 ), ( 118, 172 )], 0 )
        d.ellipse( ( 184, 154, 328, 358 ), outline=255, width=36 )

    # Velm, last week.
    def barrier( d ):
        for y in ( 148, 260 ):
            d.rectangle( ( 76, y, 436, y + 70 ), fill=255 )
            for i in range( 5 ):
                poly( d, [( 92 + i * 80, y ), ( 128 + i * 80, y ), ( 92 + i * 80, y + 70 ), ( 56 + i * 80, y + 70 )], 0 )
        for x in ( 128, 352 ):
            d.rectangle( ( x, 112, x + 30, 430 ), fill=255 )

    def lookout( d ):
        d.rounded_rectangle( ( 84, 84, 428, 428 ), 36, outline=255, width=28 )
        d.ellipse( ( 190, 160, 478, 448 ), fill=255 )
        d.rectangle( ( 428, 110, 472, 450 ), fill=0 )
        d.rectangle( ( 110, 428, 450, 472 ), fill=0 )
        d.rounded_rectangle( ( 84, 84, 428, 428 ), 36, outline=255, width=28 )
        d.arc( ( 214, 220, 476, 340 ), 150, 250, fill=0, width=12 )
        for x, y in ( ( 150, 160 ), ( 210, 130 ), ( 146, 330 ) ):
            d.ellipse( ( x - 9, y - 9, x + 9, y + 9 ), fill=255 )

    def turret( d ):
        d.rounded_rectangle( ( 148, 196, 304, 306 ), 30, fill=255 )
        for y in ( 206, 256 ):
            d.rectangle( ( 296, y, 436, y + 28 ), fill=255 )
        d.rectangle( ( 206, 306, 246, 350 ), fill=255 )
        poly( d, [( 226, 330 ), ( 346, 430 ), ( 304, 430 ), ( 226, 366 ), ( 148, 430 ), ( 106, 430 )] )
        d.ellipse( ( 186, 226, 230, 270 ), fill=0 )
        d.arc( ( 96, 96, 256, 256 ), 180, 270, fill=255, width=16 )

    def tent( d ):
        poly( d, [( 256, 100 ), ( 440, 400 ), ( 72, 400 )] )
        poly( d, [( 256, 210 ), ( 330, 400 ), ( 182, 400 )], 0 )
        d.line( ( 256, 100, 222, 66 ), fill=255, width=16 )
        d.line( ( 256, 100, 290, 66 ), fill=255, width=16 )
        d.rectangle( ( 64, 400, 448, 424 ), fill=255 )

    def aid( d ):
        d.rounded_rectangle( ( 84, 150, 428, 410 ), 30, fill=255 )
        d.rounded_rectangle( ( 196, 96, 316, 170 ), 18, outline=255, width=22 )
        d.rectangle( ( 228, 194, 284, 366 ), fill=0 )
        d.rectangle( ( 170, 252, 342, 308 ), fill=0 )

    def leave( d ):
        poly( d, [( 330, 70 ), ( 390, 160 ), ( 390, 292 ), ( 270, 292 ), ( 270, 160 )] )
        poly( d, [( 270, 220 ), ( 222, 300 ), ( 270, 300 )] )
        poly( d, [( 390, 220 ), ( 438, 300 ), ( 390, 300 )] )
        d.ellipse( ( 306, 160, 354, 208 ), fill=0 )
        poly( d, [( 296, 308 ), ( 364, 308 ), ( 330, 372 )] )
        d.rounded_rectangle( ( 78, 316, 238, 424 ), 14, fill=255 )
        d.rounded_rectangle( ( 128, 280, 190, 326 ), 12, outline=255, width=16 )

    def hatches( d ):
        for j in range( 3 ):
            for i in range( 3 ):
                x, y = 88 + i * 116, 88 + j * 116
                if ( i + j * 3 ) in ( 1, 3, 5, 8 ):
                    d.rounded_rectangle( ( x, y, x + 100, y + 100 ), 14, fill=255 )
                    d.rectangle( ( x + 45, y + 12, x + 55, y + 88 ), fill=0 )
                else:
                    d.rounded_rectangle( ( x, y, x + 100, y + 100 ), 14, outline=255, width=15 )

    def hole( d ):
        pts = []
        for i in range( 22 ):
            a, r = i * math.pi / 11, 180 if i % 2 else 128
            pts.append( ( 256 + r * math.cos( a ), 256 + r * math.sin( a ) ) )
        poly( d, pts )
        d.ellipse( ( 158, 158, 354, 354 ), fill=0 )
        for x, y in ( ( 220, 230 ), ( 290, 210 ), ( 262, 296 ) ):
            d.ellipse( ( x - 9, y - 9, x + 9, y + 9 ), fill=255 )

    def sawblade( d ):
        for i in range( 16 ):
            a = i * math.pi / 8
            poly( d, [( 256 + 140 * math.cos( a ), 256 + 140 * math.sin( a ) ), ( 256 + 188 * math.cos( a + 0.32 ), 256 + 188 * math.sin( a + 0.32 ) ), ( 256 + 140 * math.cos( a + 0.4 ), 256 + 140 * math.sin( a + 0.4 ) )] )
        d.ellipse( ( 108, 108, 404, 404 ), fill=255 )
        d.ellipse( ( 206, 206, 306, 306 ), fill=0 )
        d.ellipse( ( 236, 236, 276, 276 ), fill=255 )

    cream, ochre, red = ( 236, 218, 176 ), ( 240, 176, 72 ), ( 232, 104, 78 )
    blue, green, ivory, grey = ( 140, 196, 236 ), ( 150, 206, 112 ), ( 236, 232, 214 ), ( 206, 210, 214 )
    for role, draw, k in (
            ( "schlafhalle", capsule, blue ), ( "kaeltezentrale", coldtank, blue ), ( "weckraum", sunrise, ochre ),
            ( "kinderdeck", bear, ochre ), ( "wachquartier", eye, ivory ), ( "geraetedeck", rover, ivory ),
            ( "saatkammer", ear, green ), ( "schule", book, ivory ), ( "gedenkraum", plaque, ochre ),
            ( "enterdeck", cut, red ), ( "wachhalle", roundgate, ivory ),
            ( "schalterhalle", coins, ochre ), ( "wartezimmer", chair, cream ), ( "kernsaal", onecore, blue ),
            ( "huellenkammer", hanger, cream ), ( "auslese", head, red ), ( "tresor", safe, ochre ),
            ( "zaehlraum", counter, ochre ), ( "registratur", cards, cream ), ( "altbestand", hourglass, cream ),
            ( "ausschuss", bin_, cream ), ( "vorzimmer", bell, ochre ), ( "siebenhalle", seven, ochre ),
            ( "andockrampe", cuffs, ochre ), ( "aussengalerie", shade, ochre ), ( "aufnahme", finger, grey ),
            ( "effekten", case, grey ), ( "zellenblock", bars, grey ), ( "wachturm", tower, grey ),
            ( "essensausgabe", tray, grey ), ( "verhoer", lampcone, grey ), ( "einzelhaft", slit, red ),
            ( "hofgang", rounds, grey ), ( "schildsteuerung", heatshield, ochre ), ( "nullzelle", nought, red ),
            ( "barrikade", barrier, ochre ), ( "aussicht", lookout, cream ), ( "geschuetzgasse", turret, green ),
            ( "notlager", tent, cream ), ( "lazarett", aid, red ), ( "umsiedlung", leave, blue ),
            ( "schottzentrale", hatches, green ), ( "bresche", hole, red ), ( "schnittstelle", sawblade, red ) ):
        sign( role, draw, k )


GLOW = { "display_plot": 1.5, "display_holo": 2.2, "display_nav": 1.7, "display_ship": 1.5, "display_scan": 1.6, "display_lots": 1.6, "display_dial": 1.1,
         "display_scratch": 0.22, "display_world": 1.0, "display_offer": 1.2, "display_offerno": 1.0 }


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
    places()
    signs()
    more_signs()
    path = os.path.join( DECALS, "decals.txt" )
    with open( path, encoding="utf-8" ) as f:
        old = [l for l in f.read().splitlines() if not l.startswith( ( "decal display_", "decal sign_" ) )]
    with open( path, "w", encoding="utf-8", newline="\n" ) as f:
        f.write( "\n".join( old + lines() ) + "\n" )
    print( len( lines() ), "screens and signs" )


if __name__ == "__main__":
    main()
