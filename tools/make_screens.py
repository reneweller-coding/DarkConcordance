"""The ship's and the market's screens and the pictograms at their doors, drawn (Pillow, no picture model).

Screens:  assets/textures/decals/display_<what>.png, glowing by their own picture: the bridge's main screens, the watch
          stations' boards, the plotting table and the picture that hangs over it, the cargo office's manifest, the
          guards' cameras, the sickbay's monitor; the market's prices, the Taxator's lots, the measuring stand; the ark's
          promised world, its watch's strokes, its sleepers; the clock scratched into a cell's wall; the Concession's
          bill, Velm's bulkheads; the hearing's agenda, its evidence and its vote; the Mill's shifts and
          penalties; the archon's voice, its survey of the Rim; the outdoor stations' boards (open_places). No words in them, only figures and marks: they are the same in every language.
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

def inner_places():
    """The hearing's agenda, its evidence, its vote and the replay; the racks' number, thirty to one, the shifts, the
    penalties; the archon's voice, one in forty, the survey of the Rim."""
    s = Screen( 512, 312, 0, ( 8, 18, 30 ) )   # today's petitions: number, how far, how long; ours lit
    for i, ( no, k ) in enumerate( ( ( "4.407", DIM ), ( "4.408", DIM ), ( "4.409", DIM ), ( "4.410", DIM ), ( "4.411", AMBER ), ( "4.412", CYAN ), ( "4.413", CYAN ) ) ):
        y = 18 + i * 41
        if k == AMBER:
            s.box( 8, y - 6, 504, y + 34, fill=( 74, 44, 14 ), line=AMBER, width=3, r=6 )
        s.text( 22, y, no, PALE if k == AMBER else k, 26 )
        s.box( 122, y + 6, 122 + ( 230 if i < 4 else 96 if i == 4 else 20 ), y + 22, fill=k, r=4 )
        s.box( 122, y + 6, 352, y + 22, line=k, width=1.5, r=4 )
        s.text( 368, y, "400 ms" if i < 5 else "- -", PALE if k == AMBER else k, 24 )
        s.ring( 482, y + 14, 9, fill=GREEN if i < 4 else AMBER if i == 4 else None, line=k )
    s.save( "display_agenda" )

    s = Screen( 640, 412, 40, ( 6, 16, 26 ) )   # moons go into the mill, people into its machines, a gate comes out
    for x, y, r in ( ( 74, 90, 40 ), ( 86, 208, 28 ), ( 64, 304, 34 ) ):
        planet( s, x, y, r )
        s.line( [( x + r + 12, y ), ( 196, 206 )], AMBER, 3 )
    for i in range( 9 ):
        x, y = 156 + ( i % 3 ) * 36, 318 + ( i // 3 ) * 28
        s.ring( x, y, 7, fill=RED )
        s.box( x - 7, y + 8, x + 7, y + 20, fill=RED, r=4 )
    s.line( [( 220, 300 ), ( 252, 252 )], RED, 4 )
    s.box( 210, 150, 318, 254, fill=( 30, 40, 52 ), line=PALE, width=3, r=8 )
    for a in range( 8 ):
        c = a * math.pi / 4
        s.line( [( 264 + 20 * math.cos( c ), 202 + 20 * math.sin( c ) ), ( 264 + 40 * math.cos( c ), 202 + 40 * math.sin( c ) )], AMBER, 6 )
    s.ring( 264, 202, 26, line=AMBER, width=6 )
    s.line( [( 330, 202 ), ( 404, 202 )], CYAN, 5 )
    s.d.polygon( [( 800, 380 ), ( 844, 404 ), ( 800, 428 )], fill=CYAN )
    for r, w in ( ( 100, 8 ), ( 84, 3 ) ):
        s.ring( 526, 202, r, line=CYAN, width=w )
    for a in range( 24 ):
        c = a * math.pi / 12
        if a < 17:
            s.line( [( 526 + 86 * math.cos( c ), 202 + 86 * math.sin( c ) ), ( 526 + 98 * math.cos( c ), 202 + 98 * math.sin( c ) )], PALE, 5 )
    for x, y in ( ( 500, 180 ), ( 540, 220 ), ( 528, 168 ), ( 506, 230 ), ( 560, 190 ) ):
        s.ring( x, y, 2.5, fill=PALE )
    s.box( 3, 3, 636, 408, line=DIM, width=3, r=6 )
    s.save( "display_evidence" )

    s = Screen( 640, 404, 0, ( 8, 16, 26 ) )   # nine against twenty-one
    for i in range( 30 ):
        a = math.pi * ( 1.0 + i % 10 / 9.0 )
        r = 158 + 38 * ( i // 10 )
        stop = i % 10 in ( 2, 5, 8 )
        s.ring( 320 + r * math.cos( a ) * 1.18, 286 + r * math.sin( a ), 15, fill=GREEN if stop else AMBER )
    s.text( 250, 244, "9", GREEN, 70, True )
    s.line( [( 320, 212 ), ( 320, 276 )], DIM, 4 )
    s.text( 392, 244, "21", AMBER, 70, True )
    s.box( 60, 330, 60 + 520 * 0.3, 364, fill=GREEN, r=6 )
    s.box( 64 + 520 * 0.3, 330, 580, 364, fill=AMBER, r=6 )
    s.box( 3, 3, 636, 400, line=DIM, width=3, r=6 )
    s.save( "display_vote" )

    s = Screen( 512, 308, 0, ( 14, 14, 30 ) )   # the replay: three figures, the time it will take
    for x, k in ( ( 128, AMBER ), ( 256, CYAN ), ( 384, ( 186, 140, 236 ) ) ):
        s.ring( x, 84, 24, fill=k )
        s.box( x - 40, 116, x + 40, 208, fill=k, r=26 )
        for y in range( 66, 212, 9 ):
            s.line( [( x - 46, y ), ( x + 46, y )], ( 14, 14, 30 ), 2.5 )
    s.ring( 26, 26, 10, fill=RED )
    s.text( 256, 246, "03:05:00", PALE, 34, True )
    s.box( 40, 278, 472, 288, line=DIM, width=2, r=4 )
    s.box( 40, 278, 126, 288, fill=RED, r=4 )
    s.save( "display_replay" )

    s = Screen( 256, 156, 0, ( 10, 18, 28 ) )   # the rack's number, its load
    s.text( 128, 62, "41", PALE, 86, True )
    s.box( 20, 118, 236, 138, line=CYAN, width=3, r=5 )
    s.box( 24, 122, 232, 134, fill=CYAN, r=3 )
    s.save( "display_rack" )

    s = Screen( 300, 374, 0, ( 14, 14, 20 ) )   # thirty to one
    s.text( 150, 76, "30", RED, 96, True )
    s.line( [( 54, 146 ), ( 246, 146 )], DIM, 5 )
    s.text( 150, 206, "1", PALE, 84, True )
    for i in range( 30 ):
        s.box( 24 + ( i % 15 ) * 17, 280 + ( i // 15 ) * 26, 36 + ( i % 15 ) * 17, 300 + ( i // 15 ) * 26, fill=RED, r=2 )
    s.box( 24, 340, 36, 360, fill=PALE, r=2 )
    s.save( "display_ratio" )

    s = Screen( 1024, 256, 0, ( 8, 20, 26 ) )   # seven shifts, round the clock, no gap; a line by hand in the last
    for x in range( 13 ):
        s.line( [( 120 + x * 72, 14 ), ( 120 + x * 72, 242 )], GRID, 1.5 )
    for i in range( 7 ):
        y = 18 + i * 32
        s.text( 26, y - 3, str( i + 1 ), PALE, 25 )
        s.ring( 78, y + 11, 8, fill=GREEN if i != 6 else AMBER )
        for j in range( 3 ):
            a = 120 + ( ( j * 4 + i ) % 12 ) * 72
            if i < 6:
                s.box( a + 2, y, min( 984, a + 286 ), y + 22, fill=( CYAN, DIM, ( 62, 150, 170 ) )[j], r=4 )
    s.box( 120, 210, 984, 232, line=AMBER, width=2, r=4 )
    pts = []
    for i in range( 150 ):   # somebody's hand
        pts.append( ( 150 + i * 4.1, 221 + 7 * math.sin( i * 1.1 ) * ( 0.4 + 0.6 * math.sin( i * 0.37 ) ** 2 ) + ( 3 if i % 13 == 0 else 0 ) ) )
    for i in range( 0, 150, 1 ):
        if i % 19 > 1 and i + 1 < 150:
            s.line( pts[i:i + 2], PALE, 2.4 )
    s.save( "display_shift" )

    s = Screen( 1024, 256, 0, ( 24, 8, 8 ) )   # what each is good for: a miss 2, a refusal 10, a word with strangers 30
    def cross( x, y, r, k ):
        s.ring( x, y, r, line=k, width=4 )
        s.ring( x, y, r * 0.45, line=k, width=3 )
        s.line( [( x + r * 0.7, y - r * 1.2 ), ( x + r * 1.5, y - r * 0.4 )], k, 5 )
        s.line( [( x + r * 1.5, y - r * 1.2 ), ( x + r * 0.7, y - r * 0.4 )], k, 5 )
    cross( 66, 52, 22, AMBER )
    s.box( 38, 108, 94, 150, line=AMBER, width=5, r=6 )
    s.line( [( 34, 154 ), ( 98, 104 )], RED, 6 )
    s.ring( 50, 206, 14, fill=AMBER )
    s.ring( 88, 206, 14, line=AMBER, width=4 )
    s.line( [( 60, 226 ), ( 80, 226 )], AMBER, 4 )
    for j, n in enumerate( ( 2, 10, 30 ) ):
        y = 52 + j * 77
        s.text( 176, y, str( n ), PALE, 50, True )
        for i in range( n ):
            s.box( 226 + ( i % 15 ) * 19, y - 22 + ( i // 15 ) * 24, 240 + ( i % 15 ) * 19, y - 4 + ( i // 15 ) * 24, fill=RED, r=2 )
    s.line( [( 540, 16 ), ( 540, 240 )], ( 110, 34, 26 ), 3 )
    for i in range( 14 ):   # who has how much
        x = 566 + i * 32
        v = ( 82, 12, 34, 60, 4, 22, 46, 90, 30, 8, 54, 16, 70, 38 )[i]
        s.box( x, 200 - v * 1.8, x + 22, 200, fill=RED if v > 50 else AMBER if v > 20 else ( 130, 60, 34 ), r=2 )
        s.box( x, 210, x + 22, 226, fill=( 96, 44, 32 ), r=2 )
    s.save( "display_penalty" )

    s = Screen( 768, 300, 0, ( 4, 10, 22 ) )   # a voice
    for k, a, w in ( ( ( 30, 72, 120 ), 104, 3 ), ( ( 60, 130, 190 ), 82, 3 ), ( ( 190, 226, 246 ), 60, 5 ) ):
        s.line( [( x, 150 + a * math.sin( x * 0.031 + a ) * math.sin( x * 0.0127 + a * 0.02 ) * math.sin( x * math.pi / 768 ) ) for x in range( 0, 768, 4 )], k, w )
    s.line( [( 0, 150 ), ( 768, 150 )], ( 22, 48, 78 ), 1.5 )
    s.save( "display_voice" )

    s = Screen( 320, 202, 0, ( 18, 14, 10 ) )   # one in forty, reckoned again and again
    s.text( 160, 52, "1 : 40", PALE, 58, True )
    for i in range( 40 ):
        s.ring( 28 + ( i % 10 ) * 29, 108 + ( i // 10 ) * 24, 8, fill=( 240, 190, 104 ) if i != 26 else ( 74, 34, 28 ) )
    s.save( "display_fortieth" )

    s = Screen( 640, 640, 0, ( 6, 16, 30 ) )   # the Rim from above
    for r in range( 60, 320, 52 ):
        s.ring( 320, 320, r, line=GRID, width=1.5 )
    for i in range( 24 ):
        a = i * math.pi / 12
        s.line( [( 320 + 60 * math.cos( a ), 320 + 60 * math.sin( a ) ), ( 320 + 314 * math.cos( a ), 320 + 314 * math.sin( a ) )], ( 10, 34, 52 ), 1 )
    last = None
    for i in range( 34 ):
        a, r = i * 2.399, 54 + i * 7.4
        x, y = 320 + r * math.cos( a ), 320 + r * math.sin( a )
        if last and i % 3:
            s.line( [last, ( x, y )], DIM, 1.5 )
        last = ( x, y )
        if i % 5 == 1:
            s.ring( x, y, 15, line=RED, width=3 )
            s.line( [( x - 10, y - 10 ), ( x + 10, y + 10 )], RED, 3 )
        s.ring( x, y, 5 if i % 4 else 8, fill=PALE if i % 5 != 1 else RED )
    s.ring( 320, 320, 14, fill=AMBER )
    s.save( "display_survey", round_=True )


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


def hall_signs():
    """The signs before the four halls where the fights end."""
    def scales( d ):
        d.rectangle( ( 244, 96, 268, 410 ), fill=255 )
        d.rectangle( ( 172, 404, 340, 434 ), fill=255 )
        d.line( ( 104, 150, 408, 150 ), fill=255, width=24 )
        for x in ( 112, 400 ):
            d.chord( ( x - 66, 200, x + 66, 308 ), 0, 180, fill=255 )
            d.line( ( x, 150, x, 254 ), fill=255, width=10 )

    def ring( d ):
        d.ellipse( ( 90, 90, 422, 422 ), outline=255, width=36 )
        poly( d, [( 256, 150 ), ( 350, 340 ), ( 162, 340 )] )

    def column( d ):
        for x, y in ( ( 130, 180 ), ( 256, 120 ), ( 382, 180 ) ):
            d.ellipse( ( x - 46, y - 46, x + 46, y + 46 ), fill=255 )
            d.line( ( x, y, x, 420 ), fill=255, width=22 )

    def core( d ):
        poly( d, [( 256, 80 ), ( 408, 256 ), ( 256, 432 ), ( 104, 256 )] )
        d.ellipse( ( 196, 196, 316, 316 ), fill=0 )

    for role, draw, k in ( ( "taxatorplatz", scales, ( 240, 176, 72 ) ), ( "gartenarena", ring, ( 232, 104, 78 ) ),
                           ( "kolonnenhalle", column, ( 240, 186, 78 ) ), ( "kernkammer", core, ( 128, 224, 208 ) ) ):
        sign( role, draw, k )


def inner_signs():
    """At the doors of the hearing, of the core, of the Mill, of the moon."""
    def star( d, x, y, r, n=8, inner=0.5, fill=255 ):
        poly( d, [( x + ( r if i % 2 == 0 else r * inner ) * math.cos( i * math.pi / n ), y + ( r if i % 2 == 0 else r * inner ) * math.sin( i * math.pi / n ) ) for i in range( 2 * n )], fill )

    def person( d, x, y, k, fill=255 ):
        d.ellipse( ( x - 34 * k, y - 96 * k, x + 34 * k, y - 28 * k ), fill=fill )
        d.rounded_rectangle( ( x - 58 * k, y - 18 * k, x + 58 * k, y + 96 * k ), 40 * k, fill=fill )

    def threebench( d ):
        for x in ( 150, 256, 362 ):
            person( d, x, 218, 0.74 )
        d.rounded_rectangle( ( 84, 306, 428, 354 ), 10, fill=255 )
        d.rectangle( ( 116, 366, 396, 416 ), fill=255 )

    def foyer( d ):
        d.rounded_rectangle( ( 106, 92, 406, 262 ), 16, outline=255, width=24 )
        for y in ( 134, 172, 210 ):
            d.rectangle( ( 146, y, 366, y + 16 ), fill=255 )
        for x in ( 150, 256, 362 ):
            person( d, x, 356, 0.62 )

    def scan( d ):
        d.arc( ( 106, 84, 406, 384 ), 180, 360, fill=255, width=36 )
        d.rectangle( ( 106, 232, 142, 424 ), fill=255 )
        d.rectangle( ( 370, 232, 406, 424 ), fill=255 )
        person( d, 256, 296, 0.95 )

    def camera_( d ):
        d.rounded_rectangle( ( 84, 178, 330, 356 ), 24, fill=255 )
        poly( d, [( 340, 240 ), ( 430, 186 ), ( 430, 348 ), ( 340, 294 )] )
        d.ellipse( ( 108, 88, 200, 180 ), outline=255, width=24 )
        d.ellipse( ( 214, 88, 306, 180 ), outline=255, width=24 )
        poly( d, [( 176, 366 ), ( 238, 366 ), ( 276, 428 ), ( 138, 428 )] )

    def headset( d ):
        d.arc( ( 112, 100, 400, 388 ), 180, 360, fill=255, width=34 )
        d.rounded_rectangle( ( 86, 236, 158, 356 ), 24, fill=255 )
        d.rounded_rectangle( ( 354, 236, 426, 356 ), 24, fill=255 )
        d.arc( ( 212, 256, 408, 420 ), 10, 100, fill=255, width=22 )
        d.ellipse( ( 236, 388, 306, 432 ), fill=255 )

    def oath( d ):
        person( d, 212, 266, 1.4 )
        d.rounded_rectangle( ( 334, 160, 366, 310 ), 14, fill=255 )
        for i in range( 4 ):
            d.rounded_rectangle( ( 320 + i * 22, 92 + abs( i - 1.5 ) * 12, 336 + i * 22, 190 ), 8, fill=255 )
        d.rounded_rectangle( ( 318, 160, 404, 216 ), 16, fill=255 )

    def folder( d ):
        poly( d, [( 92, 150 ), ( 220, 150 ), ( 250, 186 ), ( 420, 186 ), ( 420, 404 ), ( 92, 404 )] )
        d.rectangle( ( 132, 236, 380, 254 ), fill=0 )
        d.rectangle( ( 132, 286, 380, 304 ), fill=0 )
        d.rectangle( ( 132, 336, 300, 354 ), fill=0 )

    def table( d ):
        d.ellipse( ( 156, 156, 356, 356 ), outline=255, width=40 )
        for i in range( 8 ):
            a = i * math.pi / 4 + math.pi / 8
            x, y = 256 + 158 * math.cos( a ), 256 + 158 * math.sin( a )
            d.ellipse( ( x - 26, y - 26, x + 26, y + 26 ), fill=255 )

    def drone( d ):
        d.ellipse( ( 186, 186, 326, 326 ), fill=255 )
        d.ellipse( ( 232, 232, 280, 280 ), fill=0 )
        for sx in ( -1, 1 ):
            for sy in ( -1, 1 ):
                x, y = 256 + sx * 118, 256 + sy * 118
                d.line( ( 256, 256, x, y ), fill=255, width=26 )
                d.ellipse( ( x - 48, y - 48, x + 48, y + 48 ), outline=255, width=20 )
        d.ellipse( ( 232, 232, 280, 280 ), fill=0 )

    def thirty( d ):
        for j, n in enumerate( ( 5, 7, 9 ) ):
            for i in range( n ):
                a = math.pi * ( 1.06 + 0.88 * i / ( n - 1 ) )
                r = 96 + j * 52
                x, y = 256 + r * math.cos( a ), 334 + r * math.sin( a )
                d.ellipse( ( x - 20, y - 20, x + 20, y + 20 ), fill=255 )
        d.rectangle( ( 146, 356, 366, 400 ), fill=255 )

    def hotcold( d ):
        d.rounded_rectangle( ( 118, 86, 178, 340 ), 30, outline=255, width=18 )
        d.ellipse( ( 88, 316, 208, 430 ), fill=255 )
        d.rectangle( ( 138, 130, 158, 340 ), fill=255 )
        for i in range( 3 ):
            a = i * math.pi / 3
            d.line( ( 332 + 90 * math.cos( a ), 256 + 90 * math.sin( a ), 332 - 90 * math.cos( a ), 256 - 90 * math.sin( a ) ), fill=255, width=24 )

    def racks( d ):
        for x in ( 92, 208, 324 ):
            d.rounded_rectangle( ( x, 92, x + 96, 420 ), 10, fill=255 )
            for j in range( 7 ):
                d.rectangle( ( x + 16, 116 + j * 42, x + 34 + ( x // 4 + j * 37 ) % 46, 132 + j * 42 ), fill=0 )

    def clocktwo( d ):
        d.ellipse( ( 72, 138, 268, 334 ), outline=255, width=24 )
        d.line( ( 170, 236, 170, 180 ), fill=255, width=18 )
        d.line( ( 170, 236, 212, 252 ), fill=255, width=18 )
        d.ellipse( ( 288, 170, 432, 314 ), fill=255 )
        for i in range( 10 ):
            a = i * math.pi / 5
            d.line( ( 360, 242, 360 + 56 * math.cos( a ), 242 + 56 * math.sin( a ) ), fill=0, width=9 )
        for y in ( 362, 392 ):
            d.rectangle( ( 120, y, 392, y + 14 ), fill=255 )

    def socket( d ):
        d.rounded_rectangle( ( 176, 84, 336, 250 ), 18, fill=255 )
        d.rectangle( ( 236, 112, 276, 222 ), fill=0 )
        poly( d, [( 206, 262 ), ( 306, 262 ), ( 256, 316 )] )
        d.rectangle( ( 92, 346, 420, 420 ), fill=255 )
        d.rectangle( ( 176, 346, 336, 384 ), fill=0 )

    def bolt( d ):
        poly( d, [( 296, 72 ), ( 142, 282 ), ( 240, 282 ), ( 200, 440 ), ( 372, 214 ), ( 268, 214 )] )

    def plan( d ):
        d.rounded_rectangle( ( 84, 100, 428, 412 ), 16, outline=255, width=24 )
        for j in range( 4 ):
            d.rectangle( ( 124 + j * 34, 146 + j * 62, 254 + j * 34, 180 + j * 62 ), fill=255 )

    def cradle( d ):
        d.arc( ( 106, 60, 406, 420 ), 20, 160, fill=255, width=36 )
        poly( d, [( 136, 220 ), ( 376, 220 ), ( 336, 350 ), ( 176, 350 )] )
        d.ellipse( ( 226, 96, 330, 200 ), fill=255 )
        d.ellipse( ( 256, 84, 350, 178 ), fill=0 )

    def crown( d ):
        d.ellipse( ( 176, 176, 336, 372 ), fill=255 )
        d.arc( ( 136, 120, 376, 300 ), 180, 360, fill=255, width=30 )
        for i in range( 5 ):
            a = math.pi * ( 1.1 + 0.2 * i )
            d.line( ( 256 + 118 * math.cos( a ), 210 + 90 * math.sin( a ), 256 + 176 * math.cos( a ), 210 + 142 * math.sin( a ) ), fill=255, width=18 )

    def flag( d ):
        d.rectangle( ( 128, 84, 158, 430 ), fill=255 )
        poly( d, [( 170, 96 ), ( 410, 168 ), ( 170, 262 )] )
        d.rounded_rectangle( ( 214, 330, 410, 420 ), 12, fill=255 )

    def kernel( d ):
        for r, w in ( ( 170, 20 ), ( 118, 20 ) ):
            d.ellipse( ( 256 - r, 256 - r, 256 + r, 256 + r ), outline=255, width=w )
        d.ellipse( ( 200, 200, 312, 312 ), fill=255 )
        for i in range( 4 ):
            a = i * math.pi / 2 + math.pi / 4
            d.line( ( 256 + 60 * math.cos( a ), 256 + 60 * math.sin( a ), 256 + 176 * math.cos( a ), 256 + 176 * math.sin( a ) ), fill=255, width=18 )

    def bowlcar( d ):
        poly( d, [( 100, 160 ), ( 412, 160 ), ( 346, 322 ), ( 166, 322 )] )
        for x in ( 190, 322 ):
            d.ellipse( ( x - 42, 334, x + 42, 418 ), fill=255 )
            d.ellipse( ( x - 14, 362, x + 14, 390 ), fill=0 )
        for x in ( 176, 256, 336 ):
            poly( d, [( x - 22, 148 ), ( x, 86 ), ( x + 22, 148 )] )

    def missed( d ):
        d.ellipse( ( 86, 156, 346, 416 ), outline=255, width=26 )
        d.ellipse( ( 160, 230, 272, 342 ), outline=255, width=24 )
        for x, y in ( ( 384, 120 ), ( 420, 220 ), ( 330, 92 ) ):
            star( d, x, y, 34, 6 )

    def jaws( d ):
        poly( d, [( 96, 90 ), ( 210, 90 ), ( 240, 410 ), ( 96, 410 )] )
        poly( d, [( 416, 90 ), ( 302, 90 ), ( 272, 410 ), ( 416, 410 )] )
        for y in ( 130, 200, 270 ):
            poly( d, [( 206 + ( y - 90 ) // 11, y - 26 ), ( 244 + ( y - 90 ) // 14, y ), ( 212 + ( y - 90 ) // 11, y + 26 )] )
        poly( d, [( 256, 62 ), ( 296, 96 ), ( 280, 142 ), ( 232, 142 ), ( 216, 96 )] )

    def whirl( d ):
        for i in range( 3 ):
            d.arc( ( 96, 96, 416, 416 ), i * 120, i * 120 + 78, fill=255, width=36 )
            a = math.radians( i * 120 + 86 )
            x, y = 256 + 142 * math.cos( a ), 256 + 142 * math.sin( a )
            t = a + math.pi / 2
            poly( d, [( x + 50 * math.cos( t ), y + 50 * math.sin( t ) ), ( x + 40 * math.cos( a ), y + 40 * math.sin( a ) ), ( x - 40 * math.cos( a ), y - 40 * math.sin( a ) )] )
        d.ellipse( ( 206, 206, 306, 306 ), fill=255 )

    def pour( d ):
        poly( d, [( 96, 96 ), ( 330, 96 ), ( 372, 168 ), ( 300, 232 ), ( 128, 232 )] )
        d.rounded_rectangle( ( 346, 176, 376, 340 ), 12, fill=255 )
        poly( d, [( 262, 350 ), ( 440, 350 ), ( 416, 424 ), ( 286, 424 )] )

    def ingots( d ):
        for x, y in ( ( 256, 128 ), ( 172, 236 ), ( 340, 236 ), ( 256, 344 ) ):
            poly( d, [( x - 54, y - 36 ), ( x + 54, y - 36 ), ( x + 78, y + 42 ), ( x - 78, y + 42 )] )

    def hookladle( d ):
        d.rectangle( ( 84, 76, 428, 106 ), fill=255 )
        d.rectangle( ( 244, 106, 268, 160 ), fill=255 )
        d.arc( ( 146, 150, 366, 390 ), 180, 360, fill=255, width=24 )
        poly( d, [( 134, 270 ), ( 378, 270 ), ( 346, 424 ), ( 166, 424 )] )

    def penalty( d ):
        d.ellipse( ( 96, 96, 416, 416 ), outline=255, width=32 )
        d.line( ( 256, 256, 256, 146 ), fill=255, width=26 )
        d.line( ( 256, 256, 336, 306 ), fill=255, width=26 )
        d.line( ( 128, 384, 384, 128 ), fill=0, width=44 )
        d.line( ( 128, 384, 384, 128 ), fill=255, width=20 )

    def window( d ):
        d.rounded_rectangle( ( 92, 100, 420, 412 ), 18, outline=255, width=28 )
        d.rectangle( ( 246, 110, 266, 402 ), fill=255 )
        person( d, 176, 306, 0.78 )
        d.rounded_rectangle( ( 310, 250, 372, 320 ), 8, fill=255 )
        d.arc( ( 350, 260, 396, 306 ), 270, 90, fill=255, width=12 )

    def sun( d ):
        d.ellipse( ( 180, 180, 332, 332 ), fill=255 )
        for i in range( 12 ):
            a = i * math.pi / 6
            d.line( ( 256 + 100 * math.cos( a ), 256 + 100 * math.sin( a ), 256 + ( 172 if i % 2 else 142 ) * math.cos( a ), 256 + ( 172 if i % 2 else 142 ) * math.sin( a ) ), fill=255, width=22 )

    def rolls_( d ):
        d.ellipse( ( 176, 84, 336, 244 ), fill=255 )
        d.ellipse( ( 176, 292, 336, 452 ), fill=255 )
        for y in ( 164, 372 ):
            d.ellipse( ( 238, y - 18, 274, y + 18 ), fill=0 )
        d.rectangle( ( 66, 236, 236, 300 ), fill=255 )
        d.rectangle( ( 276, 256, 446, 280 ), fill=255 )

    def furnace( d ):
        poly( d, [( 196, 84 ), ( 316, 84 ), ( 346, 230 ), ( 390, 330 ), ( 390, 420 ), ( 122, 420 ), ( 122, 330 ), ( 166, 230 )] )
        poly( d, [( 256, 216 ), ( 316, 330 ), ( 296, 392 ), ( 216, 392 ), ( 196, 330 )], 0 )
        poly( d, [( 256, 290 ), ( 284, 352 ), ( 270, 386 ), ( 242, 386 ), ( 228, 352 )] )

    def ribs( d ):
        for i in range( 7 ):
            d.rounded_rectangle( ( 92 + i * 48, 92 + abs( i - 3 ) * 14, 118 + i * 48, 360 ), 10, fill=255 )
        d.rectangle( ( 84, 372, 428, 414 ), fill=255 )

    def flask( d ):
        d.rectangle( ( 216, 80, 296, 160 ), fill=255 )
        d.ellipse( ( 116, 140, 396, 420 ), fill=255 )
        d.ellipse( ( 152, 176, 360, 384 ), fill=0 )
        d.pieslice( ( 166, 190, 346, 370 ), 10, 170, fill=255 )

    def coil( d ):
        d.ellipse( ( 92, 206, 420, 406 ), outline=255, width=52 )
        for i in range( 9 ):
            a = i * math.pi * 2 / 9
            x, y = 256 + 138 * math.cos( a ), 306 + 76 * math.sin( a )
            d.line( ( x - 24 * math.cos( a ), y - 24 * math.sin( a ), x + 24 * math.cos( a ), y + 24 * math.sin( a ) ), fill=0, width=11 )
        poly( d, [( 256, 74 ), ( 314, 122 ), ( 256, 170 ), ( 198, 122 )] )

    def blocks( d ):
        for x, y in ( ( 104, 104 ), ( 268, 104 ), ( 104, 268 ), ( 268, 268 ) ):
            d.rounded_rectangle( ( x, y, x + 140, y + 140 ), 14, fill=255 )
            for j in range( 3 ):
                d.rectangle( ( x + 24, y + 30 + j * 34, x + 64 + ( x + y + j * 53 ) % 52, y + 42 + j * 34 ), fill=0 )

    def voice( d ):
        poly( d, [( 92, 206 ), ( 158, 206 ), ( 248, 126 ), ( 248, 386 ), ( 158, 306 ), ( 92, 306 )] )
        for r in ( 60, 112, 164 ):
            d.arc( ( 262 - r, 256 - r, 262 + r, 256 + r ), -52, 52, fill=255, width=24 )

    def onedark( d ):
        for j in range( 5 ):
            for i in range( 5 ):
                x, y = 112 + i * 72, 112 + j * 72
                if ( i, j ) == ( 3, 2 ):
                    d.ellipse( ( x - 24, y - 24, x + 24, y + 24 ), outline=255, width=7 )
                else:
                    d.ellipse( ( x - 24, y - 24, x + 24, y + 24 ), fill=255 )

    def spider( d ):
        d.rounded_rectangle( ( 176, 200, 336, 316 ), 44, fill=255 )
        d.rectangle( ( 214, 246, 298, 268 ), fill=0 )
        for sx in ( -1, 1 ):
            for a, b in ( ( 110, 80 ), ( 200, 260 ), ( 296, 420 ) ):
                x = 256 + sx * 78
                d.line( ( x, 258, 256 + sx * 146, a, 256 + sx * 176, b ), fill=255, width=22, joint="curve" )

    def arms( d ):
        d.line( ( 128, 400, 128, 240, 220, 130 ), fill=255, width=34, joint="curve" )
        d.ellipse( ( 98, 210, 158, 270 ), fill=255 )
        d.arc( ( 196, 70, 292, 166 ), 100, 350, fill=255, width=24 )
        d.ellipse( ( 276, 250, 430, 404 ), outline=255, width=34 )
        d.ellipse( ( 334, 308, 372, 346 ), fill=255 )

    def warden( d ):
        poly( d, [( 256, 74 ), ( 410, 130 ), ( 392, 312 ), ( 256, 438 ), ( 120, 312 ), ( 102, 130 )] )
        d.ellipse( ( 172, 168, 340, 336 ), fill=0 )
        d.ellipse( ( 214, 210, 298, 294 ), fill=255 )

    def starmap( d ):
        pts = ( ( 120, 360 ), ( 190, 236 ), ( 286, 284 ), ( 330, 150 ), ( 408, 214 ) )
        d.line( [c for q in pts for c in q], fill=255, width=12 )
        for i, ( x, y ) in enumerate( pts ):
            r = 30 if i % 2 else 22
            d.ellipse( ( x - r, y - r, x + r, y + r ), fill=255 )
        d.ellipse( ( 236, 332, 336, 432 ), outline=255, width=14 )
        d.line( ( 252, 348, 320, 416 ), fill=255, width=14 )

    def key_( d ):
        d.ellipse( ( 92, 170, 252, 330 ), outline=255, width=40 )
        d.rectangle( ( 240, 232, 430, 268 ), fill=255 )
        d.rectangle( ( 340, 268, 368, 326 ), fill=255 )
        d.rectangle( ( 398, 268, 426, 344 ), fill=255 )

    def sphere( d ):
        d.ellipse( ( 166, 166, 346, 346 ), fill=255 )
        d.ellipse( ( 76, 196, 436, 316 ), outline=255, width=20 )
        d.arc( ( 176, 186, 336, 326 ), 10, 170, fill=0, width=14 )
        d.ellipse( ( 196, 76, 316, 436 ), outline=255, width=16 )

    cream, ochre, red = ( 236, 218, 176 ), ( 240, 176, 72 ), ( 232, 104, 78 )
    blue, green, ivory, violet = ( 140, 196, 236 ), ( 150, 206, 112 ), ( 236, 232, 214 ), ( 190, 160, 236 )
    for role, draw, k in (
            ( "anhoerungssaal", threebench, ochre ), ( "wandelhalle", foyer, ivory ), ( "einlass", scan, green ),
            ( "nachspiel", camera_, red ), ( "dolmetscher", headset, ivory ), ( "zeugenzimmer", oath, blue ),
            ( "aktenkammer", folder, cream ), ( "verhandlung", table, ivory ), ( "drohnendock", drone, red ),
            ( "plenarsaal", thirty, ochre ),
            ( "kaelteschleuse", hotcold, blue ), ( "gestellhalle", racks, blue ), ( "taktraum", clocktwo, red ),
            ( "kernwerkstatt", socket, ochre ), ( "stromverteilung", bolt, ochre ), ( "schichtleitung", plan, ivory ),
            ( "wiegenkammer", cradle, red ), ( "einwahl", crown, violet ), ( "vorposten", flag, violet ),
            ( "leitkern", kernel, violet ),
            ( "schlackenrampe", bowlcar, ochre ), ( "geschuetzstand", missed, red ), ( "brecherei", jaws, ochre ),
            ( "zentrifugen", whirl, ochre ), ( "giesshalle", pour, ochre ), ( "kokillen", ingots, ochre ),
            ( "kranbahn", hookladle, ochre ), ( "strafzeit", penalty, red ), ( "wohnblock", window, cream ),
            ( "sonnenblick", sun, ochre ), ( "walzwerk", rolls_, ochre ), ( "ofenhalle", furnace, red ),
            ( "rippenkammer", ribs, red ), ( "heliumwerk", flask, blue ), ( "spulenhalle", coil, ochre ),
            ( "rechenhalle", blocks, blue ), ( "stimme", voice, ivory ), ( "lichtfeld", onedark, ochre ),
            ( "robodock", spider, ivory ), ( "ersatzteile", arms, ivory ), ( "abwehr", warden, red ),
            ( "archiv_saum", starmap, blue ), ( "codetresor", key_, ochre ), ( "kernhalle", sphere, blue ) ):
        sign( role, draw, k )


def open_places():
    """The outdoor stations': where a container is from, a tug's name, the yard's shifts, a sum, the ring half closed;
    Hesper's storm, the balloon's number, what is in the spheres; Seren's falling level, the pump's count; the
    Wanderer's radar, the Concession's mark, the stamp, a pit head, the list and its red line."""
    for name, k, no in ( ( "seren", ( 96, 200, 226 ), "7.731" ), ( "halden", ( 246, 172, 74 ), "3.018" ), ( "kael", ( 236, 96, 70 ), "7.104" ) ):
        s = Screen( 384, 128, 0, ( 20, 22, 24 ) )
        s.box( 5, 5, 379, 123, line=k, width=4, r=6 )
        s.text( 24, 18, name.upper(), k, 58 )
        s.text( 26, 86, no, PALE, 24 )
        for i in range( 22 ):
            s.box( 230 + i * 6, 88, 230 + i * 6 + ( 4 if i % 3 else 2 ), 112, fill=PALE )
        s.save( "display_origin_" + name, 6 )

    s = Screen( 384, 192, 0, ( 20, 22, 24 ) )
    s.text( 192, 78, "S-19", AMBER, 104, True )
    for i in range( 9 ):
        s.d.polygon( [( ( 20 + i * 40 ) * 2, 176 * 2 ), ( ( 40 + i * 40 ) * 2, 176 * 2 ), ( ( 56 + i * 40 ) * 2, 148 * 2 ), ( ( 36 + i * 40 ) * 2, 148 * 2 )], fill=AMBER )
    s.save( "display_ytug", 6 )

    s = Screen( 704, 262, 0, ( 14, 18, 22 ) )   # three shifts, each its colour; who is on, who has gone out and not come in
    for c, k in enumerate( ( ( 236, 110, 48 ), ( 230, 182, 66 ), ( 92, 146, 206 ) ) ):
        x0 = 14 + c * 231
        s.box( x0, 12, x0 + 214, 52, fill=k, r=5 )
        s.text( x0 + 107, 32, "%d" % ( c + 1 ), ( 14, 18, 22 ), 32, True )
        s.text( x0 + 172, 32, ( "06", "14", "22" )[c], ( 14, 18, 22 ), 22, True )
        for i in range( 7 ):
            y = 66 + i * 27
            w = s.rng.randint( 70, 128 )
            s.box( x0 + 4, y, x0 + 4 + w, y + 13, fill=PALE if c == 2 else DIM, r=2 )
            red = ( c, i ) in ( ( 2, 3 ), ( 0, 5 ) )
            s.ring( x0 + 168, y + 7, 7, fill=RED if red else GREEN if c == 2 else None, line=RED if red else DIM )
            s.text( x0 + 186, y - 2, "%d" % s.rng.randint( 10, 99 ), DIM, 15 )
    s.save( "display_schicht16" )

    s = Screen( 448, 156, 0, ( 20, 14, 8 ) )
    s.text( 224, 76, "3 412,50", AMBER, 88, True )
    s.box( 20, 126, 428, 134, fill=( 90, 62, 26 ) )
    s.box( 20, 126, 232, 134, fill=AMBER )
    s.save( "display_lohn16" )

    s = Screen( 704, 232, 32 )   # the ring: fifty-two parts of a hundred closed
    cx, cy = 178, 116
    for i in range( 100 ):
        a0, a1 = ( i + 0.12 ) * 0.0628318 - math.pi / 2, ( i + 0.88 ) * 0.0628318 - math.pi / 2
        done = i < 52
        s.line( [( cx + 88 * math.cos( a ), cy + 88 * math.sin( a ) ) for a in ( a0, a1 )], AMBER if done else DIM, 15 if done else 3 )
    s.text( cx, cy, "52", PALE, 62, True )
    s.line( [( 262, 60 ), ( 330, 40 ), ( 676, 40 )], CYAN, 2 )
    for i in range( 9 ):
        x = 336 + i * 38
        s.box( x, 60, x + 32, 104, fill=( 110, 76, 30 ) if i < 5 else None, line=AMBER if i < 5 else DIM, width=2, r=3 )
        s.line( [( x + 4, 100 ), ( x + 28, 64 )], AMBER if i < 5 else DIM, 1.5 )
    s.bars( 336, 124, 676, 210, 26, CYAN, AMBER )
    s.save( "display_tor16" )

    s = Screen( 512, 282, 32, ( 22, 12, 6 ) )   # the storm from above, the refinery a point in its lee
    for i in range( 260 ):
        a, r = i * 0.19, 6 + i * 0.56
        k = tuple( int( c * ( 0.35 + 0.65 * ( i / 260 ) ) ) for c in ( 240, 142, 66 ) )
        s.line( [( 196 + r * 1.25 * math.cos( a + j * 0.09 ), 142 + r * 0.8 * math.sin( a + j * 0.09 ) ) for j in range( 3 )], k, 3.2 )
    s.ring( 366, 96, 11, line=CYAN, width=3 )
    s.ring( 366, 96, 3, fill=PALE )
    for i in range( 5 ):
        x, y = 404 + i * 20, 214 - 26 * ( i % 2 )
        s.line( [( x, y ), ( x + 18, y - 26 ), ( x + 10, y - 26 )], AMBER, 2.5 )
    s.text( 402, 28, "112", PALE, 46 )
    s.save( "display_sturm7" )

    s = Screen( 384, 272, 0, ( 40, 26, 14 ) )
    s.text( 192, 136, "17", ( 244, 226, 196 ), 236, True )
    s.save( "display_ballon17", 40 )
    for name, what, sub, k in ( ( "helium3", "He", "3", ( 246, 172, 74 ) ), ( "deuterium", "D", "2", ( 110, 206, 220 ) ) ):
        s = Screen( 256, 256, 0, ( 18, 20, 22 ) )
        s.ring( 128, 128, 120, line=k, width=8 )
        if name == "helium3":
            s.text( 62, 58, sub, k, 52, True )
            s.text( 146, 134, what, k, 116, True )
        else:
            s.text( 112, 122, what, k, 150, True )
            s.text( 186, 186, sub, k, 56, True )
        s.save( "display_" + name, round_=True )

    s = Screen( 640, 268, 32 )   # what was pumped climbs; the sea, blue, falls away from its colonies
    s.line( [( 24 + i * 18, 118 - i * 2.9 - s.rng.randint( 0, 7 ) ) for i in range( 33 )], AMBER, 4 )
    top = [( 24 + i * 18, 128 + i * 2.6 + 4 * math.sin( i * 0.9 ) ) for i in range( 33 )]
    s.d.polygon( [( x * 2, y * 2 ) for x, y in top] + [( 600 * 2, 256 * 2 ), ( 24 * 2, 256 * 2 )], fill=( 14, 70, 104 ) )
    s.line( top, CYAN, 3 )
    for i in range( 9 ):
        x = 56 + i * 64
        dead = i > 4
        for j in range( 5 ):
            a = j * 1.2566
            s.ring( x + 11 * math.cos( a ), 218 + 7 * math.sin( a ), 6, fill=( 70, 80, 84 ) if dead else ( 60, 230, 196 ) )
    s.text( 150, 14, "-12,3", RED, 46 )
    s.save( "display_pegel6" )

    s = Screen( 384, 140, 0, ( 10, 14, 16 ) )
    for i, c in enumerate( "3413" ):
        s.box( 14 + i * 91, 12, 98 + i * 91, 128, fill=( 26, 32, 36 ), line=( 60, 74, 82 ), width=2, r=8 )
        s.text( 56 + i * 91, 70, c, ( 238, 240, 236 ) if i < 3 else AMBER, 100, True )
    s.save( "display_zaehler6" )

    s = Screen( 384, 384, 0, ( 4, 20, 12 ) )
    for r in ( 60, 118, 176 ):
        s.ring( 192, 192, r, line=( 26, 96, 56 ), width=2 )
    for a in range( 0, 180, 30 ):
        c, q = math.cos( math.radians( a ) ) * 180, math.sin( math.radians( a ) ) * 180
        s.line( [( 192 - c, 192 - q ), ( 192 + c, 192 + q )], ( 18, 66, 40 ), 1.5 )
    for i in range( 34 ):
        a = -0.6 - i * 0.02
        s.line( [( 192, 192 ), ( 192 + 180 * math.cos( a ), 192 + 180 * math.sin( a ) )], ( 10, int( 34 + 128 * ( 1 - i / 34 ) ), int( 22 + 66 * ( 1 - i / 34 ) ) ), 3 )
    s.ring( 262, 128, 8, fill=PALE )
    s.line( [( 262, 128 ), ( 318, 84 )], PALE, 2 )
    s.box( 276, 132, 330, 142, fill=GREEN )
    for x, y in ( ( 120, 240 ), ( 88, 150 ), ( 226, 292 ) ):
        s.ring( x, y, 4, fill=GREEN )
    s.save( "display_radar12", round_=True )

    s = Screen( 384, 384, 0, ( 16, 20, 28 ) )   # the Concession: a shaft into a world
    s.ring( 192, 192, 184, line=( 226, 200, 140 ), width=9 )
    s.ring( 192, 214, 112, line=( 226, 200, 140 ), width=7 )
    s.d.polygon( [( 160 * 2, 52 * 2 ), ( 224 * 2, 52 * 2 ), ( 192 * 2, 268 * 2 )], fill=( 226, 200, 140 ) )
    for i in range( 3 ):
        s.line( [( 110 + i * 16, 226 + i * 28 ), ( 274 - i * 16, 226 + i * 28 )], ( 226, 200, 140 ), 5 )
    s.save( "display_siegel12", round_=True )

    s = Screen( 384, 184, 0, ( 24, 10, 10 ) )
    s.box( 20, 18, 236, 166, fill=( 206, 202, 188 ), r=3 )
    s.rows( 36, 34, 220, 120, 6, ( 116, 114, 108 ) )
    s.d.polygon( [( x * 2, y * 2 ) for x, y in ( ( 120, 128 ), ( 226, 104 ), ( 232, 136 ), ( 126, 160 ) )], outline=RED, width=9 )
    s.text( 308, 74, "41", RED, 84, True )
    s.bars( 256, 126, 364, 166, 10, RED )
    s.save( "display_vertrag12" )

    s = Screen( 640, 320, 0, ( 44, 46, 52 ) )   # Grauweide: a pit head under a low sky, a row of small people
    for y in range( 0, 236, 4 ):
        g = 40 + y // 4
        s.box( 0, y, 640, y + 4, fill=( g, g + 2, g + 6 ) )
    s.d.polygon( [( x * 2, y * 2 ) for x, y in ( ( 0, 214 ), ( 120, 168 ), ( 226, 206 ), ( 372, 180 ), ( 520, 150 ), ( 640, 196 ), ( 640, 320 ), ( 0, 320 ) )], fill=( 34, 32, 32 ) )
    for a, b in ( ( ( 300, 236 ), ( 336, 66 ) ), ( ( 372, 236 ), ( 336, 66 ) ), ( ( 312, 180 ), ( 360, 180 ) ), ( ( 322, 128 ), ( 350, 128 ) ), ( ( 336, 66 ), ( 470, 236 ) ) ):
        s.line( [a, b], ( 14, 14, 16 ), 7 )
    s.ring( 336, 62, 24, line=( 14, 14, 16 ), width=6 )
    s.box( 416, 176, 540, 240, fill=( 18, 18, 20 ) )
    for i in range( 4 ):
        s.box( 430 + i * 27, 192, 446 + i * 27, 208, fill=( 232, 176, 84 ) )
    for i in range( 9 ):
        x, h = 60 + i * 24, 40 if i % 4 else 28
        s.ring( x, 262 - h, 7, fill=( 12, 12, 14 ) )
        s.box( x - 8, 270 - h, x + 8, 284, fill=( 12, 12, 14 ), r=5 )
    s.box( 6, 6, 634, 314, line=( 86, 80, 66 ), width=5 )
    s.save( "display_grauweide" )

    s = Screen( 1024, 320, 0, ( 6, 12, 20 ) )   # places 205 to 218, and so on to forty thousand; 212 in red
    for c in range( 3 ):
        for i in range( 11 ):
            no, x0, y = ( 207 + i if c == 0 else 14_308 + i if c == 1 else 39_990 + i ), 16 + c * 338, 10 + i * 28
            hot = no == 212
            k = PALE if hot else CYAN if c == 0 else DIM
            if hot:
                s.box( x0 - 8, y - 3, x0 + 318, y + 25, fill=( 128, 22, 16 ), line=RED, width=3, r=4 )
            s.text( x0, y, "%d" % no, k, 20 )
            w = 160 * ( 1.0 - 0.2 * c - 0.012 * i )
            s.box( x0 + 72, y + 6, x0 + 72 + w, y + 16, fill=k, r=2 )
            s.text( x0 + 248, y, "%d" % ( 9 if hot else s.rng.randint( 19, 67 ) ), k, 20 )
            s.ring( x0 + 298, y + 11, 6, fill=RED if hot else GREEN if c == 0 else None, line=k )
    s.save( "display_liste12" )


def open_signs():
    def person( d, x, y, k, fill=255 ):
        d.ellipse( ( x - 34 * k, y - 96 * k, x + 34 * k, y - 28 * k ), fill=fill )
        d.rounded_rectangle( ( x - 58 * k, y - 18 * k, x + 58 * k, y + 96 * k ), 40 * k, fill=fill )

    def line( d, *pts, w=26, fill=255 ):
        d.line( [c for q in pts for c in q], fill=fill, width=w, joint="curve" )

    def box( d, *a, r=8, fill=255, **k ):
        d.rounded_rectangle( a, r, fill=fill, **k )

    def frame( d, *a, w=24, r=12 ):
        d.rounded_rectangle( a, r, outline=255, width=w )

    def ring( d, x, y, r, w=24 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=w )

    def ball( d, x, y, r, fill=255 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=fill )

    def flake( d, x, y, r, w=16 ):
        for i in range( 3 ):
            a = i * math.pi / 3 + math.pi / 6
            c, q = math.cos( a ) * r, math.sin( a ) * r
            line( d, ( x - c, y - q ), ( x + c, y + q ), w=w )

    def suit( d ):
        ball( d, 256, 156, 74 )
        box( d, 206, 128, 306, 184, r=26, fill=0 )
        box( d, 176, 238, 336, 372, r=34 )
        for x in ( 122, 344 ):
            box( d, x, 246, x + 46, 372, r=22 )
        for x in ( 192, 264 ):
            box( d, x, 382, x + 56, 438, r=10 )

    def crate( d ):
        for x, y in ( ( 84, 262 ), ( 262, 262 ), ( 172, 110 ) ):
            box( d, x, y, x + 168, y + 142 )
            for i in range( 3 ):
                d.rectangle( ( x + 32 + i * 44, y + 22, x + 46 + i * 44, y + 120 ), fill=0 )

    def tug( d ):
        poly( d, [( 78, 216 ), ( 324, 216 ), ( 396, 256 ), ( 396, 330 ), ( 78, 330 )] )
        box( d, 224, 140, 330, 214 )
        box( d, 244, 160, 310, 196, fill=0 )
        d.rectangle( ( 412, 196, 440, 400 ), fill=255 )
        for x in ( 140, 300 ):
            line( d, ( x, 340 ), ( x, 416 ), w=30 )

    def beams( d ):
        for y in ( 126, 236, 346 ):
            for q in ( y, y + 56 ):
                d.rectangle( ( 86, q, 426, q + 20 ), fill=255 )
            d.rectangle( ( 86, y + 30, 426, y + 46 ), fill=255 )

    def weld( d ):
        line( d, ( 110, 404 ), ( 110, 250 ), ( 226, 150 ), ( 262, 262 ), w=36 )
        for i in range( 9 ):
            a = i * math.pi / 4.5
            line( d, ( 282 + 34 * math.cos( a ), 322 + 34 * math.sin( a ) ), ( 282 + ( 92 if i % 2 else 66 ) * math.cos( a ), 322 + ( 92 if i % 2 else 66 ) * math.sin( a ) ), w=16 )
        d.rectangle( ( 172, 420, 430, 444 ), fill=255 )

    def cut( d ):
        d.rectangle( ( 84, 300, 236, 336 ), fill=255 )
        d.rectangle( ( 276, 300, 428, 336 ), fill=255 )
        poly( d, [( 216, 84 ), ( 296, 84 ), ( 296, 190 ), ( 262, 256 ), ( 250, 256 ), ( 216, 190 )] )
        for x in ( 206, 256, 306 ):
            line( d, ( 256, 330 ), ( x, 430 ), w=14 )

    def shifts( d ):
        for i, x in enumerate( ( 126, 256, 386 ) ):
            person( d, x, 230 if i == 1 else 262, 0.92 if i == 1 else 0.7 )
        ring( d, 256, 388, 46, 18 )
        line( d, ( 256, 388 ), ( 256, 358 ), w=12 )
        line( d, ( 256, 388 ), ( 278, 398 ), w=12 )

    def pay( d ):
        frame( d, 84, 96, 428, 298 )
        ball( d, 256, 196, 58 )
        ball( d, 256, 196, 26, 0 )
        poly( d, [( 176, 330 ), ( 336, 330 ), ( 296, 392 ), ( 216, 392 )] )
        d.rectangle( ( 120, 404, 392, 428 ), fill=255 )

    def bunks( d ):
        for y in ( 126, 230, 334 ):
            box( d, 84, y + 44, 428, y + 70 )
            ball( d, 134, y + 18, 24 )
            box( d, 168, y + 2, 400, y + 40, r=16 )

    def drone( d ):
        for sx in ( -1, 1 ):
            for sy in ( -1, 1 ):
                line( d, ( 256, 256 ), ( 256 + sx * 112, 256 + sy * 112 ) )
                ring( d, 256 + sx * 112, 256 + sy * 112, 48, 20 )
        ball( d, 256, 256, 66 )
        poly( d, [( 236, 316 ), ( 276, 316 ), ( 256, 420 )] )

    def coils( d ):
        for x in ( 176, 336 ):
            ring( d, x, 246, 92, 46 )
        box( d, 84, 362, 428, 404 )

    def arcpart( d ):
        d.arc( ( 76, 130, 436, 490 ), 180, 300, fill=255, width=64 )
        d.arc( ( 76, 130, 436, 490 ), 310, 360, fill=255, width=14 )
        for i in range( 4 ):
            a = math.radians( 196 + i * 28 )
            line( d, ( 256 + 118 * math.cos( a ), 310 + 118 * math.sin( a ) ), ( 256 + 180 * math.cos( a ), 310 + 180 * math.sin( a ) ), w=12, fill=0 )

    def control( d ):
        frame( d, 76, 92, 436, 288 )
        d.arc( ( 186, 124, 326, 264 ), -90, 98, fill=255, width=26 )
        d.arc( ( 186, 124, 326, 264 ), 98, 270, fill=255, width=6 )
        poly( d, [( 112, 330 ), ( 400, 330 ), ( 436, 416 ), ( 76, 416 )] )

    def gate( d ):
        ring( d, 256, 256, 168, 44 )
        d.rectangle( ( 226, 60, 286, 150 ), fill=0 )
        for x in ( 196, 316 ):
            poly( d, [( x, 78 ), ( x + ( 24 if x < 256 else -24 ), 108 ), ( x, 138 )] )
        ball( d, 256, 256, 34 )

    def wind( d, y0=0 ):
        for y, x, r in ( ( 176, 330, 46 ), ( 256, 372, 40 ), ( 336, 296, 40 ) ):
            line( d, ( 92, y + y0 ), ( x, y + y0 ) )
            d.arc( ( x - r, y + y0 - 2 * r + 13, x + r, y + y0 + 13 ), -90, 90, fill=255, width=26 )

    def pad( d ):
        ring( d, 256, 256, 170, 26 )
        for x in ( 186, 298 ):
            box( d, x, 160, x + 28, 352, r=4 )
        box( d, 190, 242, 322, 270, r=4 )

    def cups( d ):
        line( d, ( 256, 200 ), ( 256, 430 ) )
        for a in ( -0.5, 1.6, 3.7 ):
            x, y = 256 + 118 * math.cos( a ), 178 + 62 * math.sin( a )
            line( d, ( 256, 178 ), ( x, y ), w=18 )
            ball( d, x, y, 34 )
        d.rectangle( ( 176, 412, 336, 436 ), fill=255 )

    def columns( d ):
        for x, y in ( ( 118, 150 ), ( 222, 90 ), ( 326, 180 ) ):
            box( d, x, y, x + 72, 420, r=30 )
            for i in range( 3 ):
                d.rectangle( ( x, 236 + i * 56, x + 72, 246 + i * 56 ), fill=0 )

    def flask( d ):
        for x, h in ( ( 146, 150 ), ( 256, 230 ), ( 366, 110 ) ):
            frame( d, x - 34, 96, x + 34, 410, w=18, r=30 )
            box( d, x - 20, 396 - h, x + 20, 396, r=16 )

    def compressor( d ):
        ring( d, 178, 270, 104, 34 )
        for i in range( 3 ):
            a = i * math.pi / 3
            line( d, ( 178 - 90 * math.cos( a ), 270 - 90 * math.sin( a ) ), ( 178 + 90 * math.cos( a ), 270 + 90 * math.sin( a ) ), w=14 )
        box( d, 310, 150, 420, 374 )
        for i in range( 4 ):
            d.rectangle( ( 310, 184 + i * 46, 420, 196 + i * 46 ), fill=0 )

    def balloon( d ):
        ball( d, 256, 206, 132 )
        for x in ( 60, 104 ):
            d.arc( ( 256 - x, 74, 256 + x, 338 ), 0, 360, fill=0, width=8 )
        line( d, ( 188, 324 ), ( 226, 396 ), w=10 )
        line( d, ( 324, 324 ), ( 286, 396 ), w=10 )
        box( d, 212, 394, 300, 440 )

    def flame( d ):
        poly( d, [( 256, 70 ), ( 346, 214 ), ( 376, 310 ), ( 326, 412 ), ( 186, 412 ), ( 136, 310 ), ( 176, 224 ), ( 212, 264 )] )
        poly( d, [( 256, 256 ), ( 306, 340 ), ( 286, 400 ), ( 226, 400 ), ( 206, 340 )], 0 )

    def pipes( d ):
        for y in ( 138, 238, 338 ):
            box( d, 72, y, 440, y + 46, r=4 )
            for x in ( 156, 330 ):
                box( d, x, y - 14, x + 26, y + 60, r=4 )

    def twelve( d ):
        for i in range( 12 ):
            x, y = 110 + ( i % 4 ) * 97, 136 + ( i // 4 ) * 118
            if i == 7:
                ring( d, x, y, 34, 10 )
            else:
                ball( d, x, y, 36 )

    def dials( d ):
        for i in range( 4 ):
            x, y = 160 + ( i % 2 ) * 192, 160 + ( i // 2 ) * 192
            ring( d, x, y, 80, 20 )
            a = ( -2.2, -0.9, -1.3, 0.9 )[i]
            line( d, ( x, y ), ( x + 54 * math.cos( a ), y + 54 * math.sin( a ) ), w=16 )

    def spheres( d ):
        for x, y, r in ( ( 158, 250, 82 ), ( 346, 250, 82 ) ):
            ball( d, x, y, r )
            for s in ( -1, 1 ):
                line( d, ( x + s * 54, y + 60 ), ( x + s * 70, 420 ), w=18 )
        d.rectangle( ( 230, 238, 274, 262 ), fill=255 )

    def loader( d ):
        line( d, ( 120, 430 ), ( 120, 150 ), ( 366, 110 ), w=34 )
        line( d, ( 366, 110 ), ( 366, 250 ), w=20 )
        d.ellipse( ( 236, 256, 446, 356 ), fill=255 )
        d.rectangle( ( 70, 410, 176, 438 ), fill=255 )

    def bell( d ):
        poly( d, [( 256, 84 ), ( 336, 130 ), ( 356, 280 ), ( 402, 344 ), ( 110, 344 ), ( 156, 280 ), ( 176, 130 )] )
        ball( d, 256, 386, 40 )

    def warm( d ):
        flake( d, 150, 256, 74 )
        poly( d, [( 356, 126 ), ( 420, 260 ), ( 412, 344 ), ( 300, 344 ), ( 292, 260 )] )
        d.rectangle( ( 244, 88, 262, 424 ), fill=255 )

    def coredrill( d ):
        for x in ( 110, 402 ):
            line( d, ( 256, 84 ), ( x, 410 ), w=22 )
        d.rectangle( ( 242, 120, 270, 350 ), fill=255 )
        poly( d, [( 224, 346 ), ( 288, 346 ), ( 256, 432 )] )

    def falling( d ):
        frame( d, 80, 100, 432, 412 )
        line( d, ( 116, 160 ), ( 214, 210 ), ( 290, 224 ), ( 396, 352 ) )
        poly( d, [( 396, 300 ), ( 406, 372 ), ( 336, 352 )] )

    def glowing( d ):
        for i in range( 7 ):
            a = i * 2 * math.pi / 7
            x, y = 256 + 116 * math.cos( a ), 256 + 116 * math.sin( a )
            line( d, ( 256, 256 ), ( x, y ), w=16 )
            ball( d, x, y, 30 )
        ball( d, 256, 256, 62 )

    def scope( d ):
        poly( d, [( 206, 86 ), ( 266, 70 ), ( 312, 236 ), ( 252, 252 )] )
        d.arc( ( 176, 150, 400, 384 ), -62, 88, fill=255, width=28 )
        d.rectangle( ( 142, 392, 390, 424 ), fill=255 )
        d.rectangle( ( 176, 288, 300, 310 ), fill=255 )

    def pump( d ):
        ring( d, 256, 256, 128, 34 )
        for i in range( 5 ):
            a = i * 2 * math.pi / 5
            d.arc( ( 256 + 44 * math.cos( a ) - 48, 256 + 44 * math.sin( a ) - 48, 256 + 44 * math.cos( a ) + 48, 256 + 44 * math.sin( a ) + 48 ), math.degrees( a ) + 20, math.degrees( a ) + 160, fill=255, width=18 )
        d.rectangle( ( 66, 330, 230, 384 ), fill=255 )
        d.rectangle( ( 300, 118, 446, 172 ), fill=255 )

    def intake( d ):
        d.arc( ( 116, 96, 396, 376 ), 180, 270, fill=255, width=64 )
        d.rectangle( ( 252, 96, 440, 160 ), fill=255 )
        for y in ( 356, 402 ):
            for x in range( 80, 420, 88 ):
                d.arc( ( x, y - 18, x + 88, y + 26 ), 200, 340, fill=255, width=16 )
        poly( d, [( 108, 270 ), ( 188, 270 ), ( 148, 222 )] )

    def spring( d ):
        d.arc( ( 96, 250, 416, 430 ), 0, 180, fill=255, width=36 )
        for x in ( 176, 256, 336 ):
            line( d, ( x, 300 ), ( x - 24, 246 ), ( x + 20, 180 ), ( x - 6, 104 ), w=22 )

    def house( d ):
        poly( d, [( 256, 86 ), ( 436, 240 ), ( 76, 240 )] )
        d.rectangle( ( 122, 240, 390, 414 ), fill=255 )
        d.rectangle( ( 222, 296, 290, 414 ), fill=0 )

    def pot( d ):
        box( d, 122, 220, 390, 396, r=30 )
        d.rectangle( ( 100, 190, 412, 214 ), fill=255 )
        for x in ( 196, 256, 316 ):
            line( d, ( x, 166 ), ( x + 14, 128 ), ( x - 6, 88 ), w=16 )

    def dry( d ):
        glowing( d )
        line( d, ( 104, 408 ), ( 408, 104 ), w=54, fill=0 )
        line( d, ( 104, 408 ), ( 408, 104 ), w=26 )

    def kegs( d ):
        for x in ( 156, 356 ):
            box( d, x - 70, 118, x + 70, 404, r=26 )
            ball( d, x, 220, 36, 0 )
            d.rectangle( ( x - 70, 320, x + 70, 334 ), fill=0 )

    def derrick( d ):
        for a, b in ( ( ( 150, 420 ), ( 236, 90 ) ), ( ( 362, 420 ), ( 276, 90 ) ), ( ( 176, 320 ), ( 336, 320 ) ), ( ( 202, 220 ), ( 310, 220 ) ), ( ( 176, 320 ), ( 310, 220 ) ) ):
            line( d, a, b, w=22 )
        d.rectangle( ( 246, 100, 266, 430 ), fill=255 )

    def moondoor( d ):
        ring( d, 220, 256, 130, 34 )
        d.pieslice( ( 90, 126, 350, 386 ), 90, 270, fill=255 )
        for x, y in ( ( 392, 140 ), ( 424, 236 ), ( 388, 340 ) ):
            flake( d, x, y, 26, 10 )

    def lander( d ):
        poly( d, [( 196, 110 ), ( 316, 110 ), ( 366, 220 ), ( 336, 290 ), ( 176, 290 ), ( 146, 220 )] )
        for s in ( -1, 1 ):
            line( d, ( 256 + s * 80, 280 ), ( 256 + s * 144, 400 ), w=20 )
            d.rectangle( ( 256 + s * 144 - 34, 396, 256 + s * 144 + 34, 416 ), fill=255 )

    def radar( d ):
        for r in ( 60, 116, 172 ):
            ring( d, 256, 256, r, 14 )
        d.pieslice( ( 84, 84, 428, 428 ), -70, -28, fill=255 )

    def geyser( d ):
        poly( d, [( 100, 420 ), ( 210, 300 ), ( 302, 300 ), ( 412, 420 )] )
        for x, h in ( ( 206, 170 ), ( 256, 90 ), ( 306, 170 ) ):
            line( d, ( 256 + ( x - 256 ) * 0.4, 290 ), ( x, h ), w=24 )
            ball( d, x, h, 24 )

    def decay( d ):
        for i in range( 3 ):
            d.pieslice( ( 90, 90, 422, 422 ), i * 120 - 120, i * 120 - 60, fill=255 )
        ball( d, 256, 256, 58, 0 )
        ball( d, 256, 256, 34 )

    def casks( d ):
        for x, y in ( ( 160, 300 ), ( 352, 300 ), ( 256, 150 ) ):
            box( d, x - 66, y - 60, x + 66, y + 104, r=22 )
            poly( d, [( x, y - 26 ), ( x + 34, y + 36 ), ( x - 34, y + 36 )], 0 )

    def dish( d ):
        d.pieslice( ( 90, 60, 390, 360 ), 20, 200, fill=255 )
        line( d, ( 250, 206 ), ( 356, 104 ), w=16 )
        ball( d, 360, 100, 26 )
        poly( d, [( 230, 330 ), ( 300, 330 ), ( 346, 430 ), ( 186, 430 )] )

    def crawler( d ):
        box( d, 76, 300, 436, 408, r=54 )
        for x in ( 138, 217, 296, 374 ):
            ball( d, x, 354, 28, 0 )
        poly( d, [( 130, 284 ), ( 130, 210 ), ( 236, 210 ), ( 262, 132 ), ( 392, 132 ), ( 408, 284 )] )
        poly( d, [( 284, 156 ), ( 372, 156 ), ( 380, 212 ), ( 266, 212 )], 0 )

    def watch( d ):
        d.ellipse( ( 76, 150, 436, 362 ), outline=255, width=32 )
        ball( d, 256, 256, 62 )
        ball( d, 256, 256, 24, 0 )

    def front( d ):
        d.rectangle( ( 86, 110, 426, 420 ), fill=255 )
        for i in range( 9 ):
            x, y = 118 + ( i % 3 ) * 104, 140 + ( i // 3 ) * 82
            if i != 7:
                d.rectangle( ( x, y, x + 66, y + 52 ), fill=0 )
        d.rectangle( ( 216, 322, 296, 420 ), fill=0 )

    def desk( d ):
        person( d, 256, 206, 0.96 )
        box( d, 82, 300, 430, 346 )
        d.rectangle( ( 112, 346, 400, 418 ), fill=255 )

    def stamp( d ):
        ball( d, 256, 134, 50 )
        poly( d, [( 232, 160 ), ( 280, 160 ), ( 296, 280 ), ( 216, 280 )] )
        box( d, 142, 280, 370, 342 )
        d.rectangle( ( 112, 384, 400, 414 ), fill=255 )

    def lamp( d ):
        line( d, ( 130, 414 ), ( 130, 180 ), ( 252, 126 ), w=24 )
        poly( d, [( 220, 110 ), ( 300, 110 ), ( 366, 226 ), ( 180, 226 )] )
        d.rectangle( ( 78, 402, 434, 430 ), fill=255 )
        box( d, 260, 352, 390, 390, r=4 )

    def ranking( d ):
        for i in range( 6 ):
            w, y = 330 - i * 34, 98 + i * 54
            if i == 3:
                frame( d, 84, y, 84 + w, y + 34, w=8, r=4 )
            else:
                box( d, 84, y, 84 + w, y + 34, r=4 )

    def shelves( d ):
        frame( d, 80, 84, 432, 428, w=20, r=6 )
        for y in ( 188, 300 ):
            d.rectangle( ( 84, y, 428, y + 14 ), fill=255 )
        for j, y in enumerate( ( 116, 218, 330 ) ):
            for i in range( 5 ):
                if ( i, j ) != ( 3, 1 ):
                    d.rectangle( ( 114 + i * 60, y, 154 + i * 60, y + 68 ), fill=255 )

    cream, ochre, red = ( 236, 218, 176 ), ( 240, 176, 72 ), ( 232, 104, 78 )
    blue, green, ivory = ( 140, 196, 236 ), ( 150, 206, 112 ), ( 236, 232, 214 )
    for role, draw, k in (
            ( "anzugkammer", suit, ivory ), ( "containerfeld", crate, ochre ), ( "anleger", tug, ochre ), ( "traegerlager", beams, ochre ),
            ( "schweissplatz", weld, red ), ( "brennhalle", cut, red ), ( "schichtquartier", shifts, ivory ), ( "lohnstelle", pay, green ),
            ( "kojen", bunks, cream ), ( "drohnenstock", drone, ochre ), ( "spulenhof", coils, ochre ), ( "torsegment", arcpart, ochre ),
            ( "leitstand", control, blue ), ( "kopfstueck", gate, red ),
            ( "windschleuse", wind, ivory ), ( "landedeck", pad, ochre ), ( "wetterwarte", cups, blue ), ( "kolonnen", columns, ochre ),
            ( "probenkammer", flask, blue ), ( "verdichter", compressor, ochre ), ( "ankerdeck", balloon, ochre ), ( "heizwerk", flame, red ),
            ( "rohrsteg", pipes, ochre ), ( "wohnplattform", twelve, cream ), ( "steuerraum", dials, red ), ( "kugeltanks", spheres, blue ),
            ( "verladearm", loader, ochre ), ( "glockendeck", bell, red ),
            ( "waermeschleuse", warm, ochre ), ( "bohrfeld", coredrill, blue ), ( "foerderbuero", falling, ivory ), ( "leuchtfeld", glowing, green ),
            ( "messhuette", scope, green ), ( "pumpwerk", pump, ochre ), ( "saugfeld", intake, blue ), ( "heisse_quelle", spring, ochre ),
            ( "wohnhuette", house, cream ), ( "kueche", pot, cream ), ( "trockenfeld", dry, red ), ( "zwischenlager", kegs, blue ),
            ( "bohrdeck", derrick, red ),
            ( "tauschleuse", moondoor, ivory ), ( "landefeld", lander, ochre ), ( "flugleitung", radar, green ), ( "geysirfeld", geyser, blue ),
            ( "zerfallswerk", decay, red ), ( "brennstofflager", casks, ochre ), ( "sternenfeld", dish, ivory ), ( "fahrzeughalle", crawler, ochre ),
            ( "schutzwache", watch, red ), ( "vorplatz", front, cream ), ( "empfang", desk, ivory ), ( "vertragsabteilung", stamp, red ),
            ( "direktion", lamp, cream ), ( "leistungsliste", ranking, blue ), ( "listenarchiv", shelves, blue ) ):
        sign( role, draw, k )


def skin_places():
    """On the outer skin of Velm: the minutes to the next outburst, the issue list, the relay's line, the can's
    number, the berths of the freight ring (nine full, one unnamed in amber)."""
    s = Screen( 384, 256, 0, ( 28, 12, 6 ) )
    s.ring( 92, 128, 44, fill=( 236, 88, 40 ) )
    for i in range( 14 ):
        a = i * 6.2832 / 14
        s.line( [( 92 + 52 * math.cos( a ), 128 + 52 * math.sin( a ) ), ( 92 + ( 74 + 14 * ( i % 3 ) ) * math.cos( a ), 128 + ( 74 + 14 * ( i % 3 ) ) * math.sin( a ) )], AMBER, 5 )
    s.text( 276, 100, "01:12", PALE, 64, True )
    s.bars( 190, 150, 368, 226, 12, AMBER, RED )
    s.box( 3, 3, 380, 252, line=( 140, 70, 30 ), width=3, r=6 )
    s.save( "display_flare3" )

    s = Screen( 320, 220, 0, ( 198, 196, 184 ) )
    for i in range( 8 ):
        y = 18 + i * 24
        s.box( 16, y, 32, y + 16, line=( 70, 68, 62 ), width=2 )
        if i < 5:
            s.line( [( 19, y + 8 ), ( 24, y + 13 ), ( 34, y - 2 )], ( 30, 60, 40 ), 3 )
        s.box( 46, y + 4, 46 + s.rng.randint( 110, 250 ), y + 12, fill=( 98, 96, 88 ) )
    s.save( "display_list3", 4 )

    s = Screen( 384, 272, 32 )
    pts = [( 36, 214 ), ( 112, 150 ), ( 192, 190 ), ( 270, 96 ), ( 348, 130 )]
    s.line( pts, CYAN, 4 )
    for i, ( x, y ) in enumerate( pts ):
        s.ring( x, y, 12, fill=RED if i == 4 else GREEN )
    s.rows( 30, 24, 230, 96, 4, DIM )
    s.text( 280, 24, "7-12", AMBER, 40 )
    s.box( 3, 3, 380, 268, line=DIM, width=3, r=6 )
    s.save( "display_relay3" )

    s = Screen( 384, 192, 0, ( 24, 30, 40 ) )
    s.text( 192, 76, "K-61", PALE, 88, True )
    s.bars( 40, 130, 344, 176, 24, PALE )
    s.save( "display_can3", 6 )

    s = Screen( 1024, 460, 0, ( 8, 18, 28 ) )
    s.ring( 512, 700, 560, 560, line=DIM, width=10 )
    for i in range( 12 ):
        a = math.radians( 238 + i * 5.8 )
        x, y = 512 + 560 * math.cos( a ), 700 + 560 * math.sin( a )
        k = AMBER if i == 9 else ( CYAN if i < 6 else DIM )
        s.line( [( x, y ), ( x + 60 * math.cos( a ), y + 60 * math.sin( a ) )], k, 8 )
        s.text( x + 92 * math.cos( a ), y + 92 * math.sin( a ), "%d" % ( i + 1 ), k, 34, True )
        if i == 9:
            s.ring( x + 30 * math.cos( a ), y + 30 * math.sin( a ), 34, line=RED, width=5 )
    s.text( 34, 30, "14:20", PALE, 72 )
    s.rows( 620, 340, 990, 430, 4, DIM )
    s.box( 3, 3, 1020, 456, line=DIM, width=3, r=8 )
    s.save( "display_berth3" )


def skin_signs():
    """At the doors on Velm's skin."""
    def hall( d ):
        d.rounded_rectangle( ( 96, 200, 380, 312 ), 40, fill=255 )
        poly( d, [( 380, 214 ), ( 438, 256 ), ( 380, 298 )] )
        for y in ( 150, 362 ):
            d.line( ( 90, y, 422, y ), fill=255, width=26 )

    def suits( d ):
        for x in ( 150, 256, 362 ):
            d.ellipse( ( x - 40, 96, x + 40, 176 ), fill=255 )
            d.rounded_rectangle( ( x - 44, 190, x + 44, 330 ), 24, fill=255 )
            for s in ( -20, 20 ):
                d.rounded_rectangle( ( x + s - 14, 336, x + s + 14, 424 ), 8, fill=255 )

    def hatch( d ):
        d.ellipse( ( 90, 90, 422, 422 ), outline=255, width=32 )
        for i in range( 8 ):
            a = i * math.pi / 4
            d.line( ( 256 + 66 * math.cos( a ), 256 + 66 * math.sin( a ), 256 + 138 * math.cos( a ), 256 + 138 * math.sin( a ) ), fill=255, width=22 )
        d.ellipse( ( 196, 196, 316, 316 ), outline=255, width=30 )

    def spanner( d ):
        d.line( ( 140, 372, 340, 172 ), fill=255, width=52 )
        d.ellipse( ( 280, 90, 420, 230 ), fill=255 )
        d.line( ( 360, 160, 444, 76 ), fill=0, width=52 )
        d.ellipse( ( 100, 332, 180, 412 ), fill=255 )

    def fins( d ):
        for i in range( 6 ):
            d.rounded_rectangle( ( 96 + i * 56, 96, 126 + i * 56, 372 ), 8, fill=255 )
        d.rectangle( ( 80, 384, 432, 420 ), fill=255 )

    def valve( d ):
        d.ellipse( ( 106, 86, 406, 386 ), outline=255, width=40 )
        for i in range( 3 ):
            a = i * math.pi / 3
            d.line( ( 256 - 140 * math.cos( a ), 236 - 140 * math.sin( a ), 256 + 140 * math.cos( a ), 236 + 140 * math.sin( a ) ), fill=255, width=22 )
        d.rectangle( ( 226, 380, 286, 440 ), fill=255 )

    def torch( d ):
        poly( d, [( 96, 110 ), ( 190, 90 ), ( 300, 236 ), ( 260, 266 )] )
        for i in range( 9 ):
            a = -0.4 + i * 0.42
            d.line( ( 310, 300, 310 + ( 90 + 30 * ( i % 2 ) ) * math.cos( a ), 300 + ( 90 + 30 * ( i % 2 ) ) * math.sin( a ) ), fill=255, width=14 )
        d.ellipse( ( 280, 270, 340, 330 ), fill=255 )

    def drum_( d ):
        d.ellipse( ( 96, 96, 416, 416 ), outline=255, width=40 )
        d.ellipse( ( 176, 176, 336, 336 ), outline=255, width=40 )
        d.line( ( 256, 376, 440, 440 ), fill=255, width=30 )

    def dishsign( d ):
        d.pieslice( ( 90, 30, 390, 330 ), 45, 225, fill=255 )
        d.line( ( 240, 180, 360, 90 ), fill=255, width=22 )
        d.ellipse( ( 342, 66, 394, 118 ), fill=255 )
        poly( d, [( 200, 300 ), ( 270, 320 ), ( 320, 430 ), ( 140, 430 )] )

    def waves( d ):
        d.rectangle( ( 240, 200, 272, 430 ), fill=255 )
        d.ellipse( ( 226, 166, 286, 226 ), fill=255 )
        for r in ( 80, 140 ):
            d.arc( ( 256 - r, 196 - r, 256 + r, 196 + r ), 140, 220, fill=255, width=26 )
            d.arc( ( 256 - r, 196 - r, 256 + r, 196 + r ), -40, 40, fill=255, width=26 )

    def bottle( d ):
        for x in ( 130, 226, 322 ):
            d.rounded_rectangle( ( x, 160, x + 62, 420 ), 30, fill=255 )
            d.rectangle( ( x + 20, 104, x + 42, 164 ), fill=255 )
        d.rectangle( ( 112, 96, 402, 118 ), fill=255 )

    def railcar( d ):
        d.rounded_rectangle( ( 100, 210, 330, 310 ), 24, fill=255 )
        for x in ( 140, 215, 290 ):
            d.ellipse( ( x - 36, 310, x + 36, 382 ), fill=255 )
        d.line( ( 300, 220, 370, 100, 440, 220 ), fill=255, width=28, joint="curve" )
        d.rectangle( ( 70, 392, 442, 414 ), fill=255 )

    def clamp( d ):
        d.rounded_rectangle( ( 150, 176, 362, 336 ), 16, fill=255 )
        for y, s in ( ( 110, 1 ), ( 402, -1 ) ):
            d.line( ( 90, y, 250, y, 250, y + s * 54 ), fill=255, width=34 )
        d.rectangle( ( 80, 100, 114, 412 ), fill=255 )

    def cranearm( d ):
        d.rectangle( ( 96, 376, 236, 430 ), fill=255 )
        d.line( ( 160, 376, 200, 180, 400, 90 ), fill=255, width=34, joint="curve" )
        d.line( ( 390, 100, 390, 250 ), fill=255, width=14 )
        d.rectangle( ( 340, 250, 440, 330 ), fill=255 )

    def anchorsign( d ):
        d.ellipse( ( 220, 70, 292, 142 ), outline=255, width=20 )
        d.rectangle( ( 242, 140, 270, 420 ), fill=255 )
        d.rectangle( ( 170, 184, 342, 212 ), fill=255 )
        d.arc( ( 110, 220, 402, 428 ), 10, 170, fill=255, width=32 )

    def warnmast( d ):
        poly( d, [( 256, 80 ), ( 434, 390 ), ( 78, 390 )] )
        d.rectangle( ( 236, 180, 276, 300 ), fill=0 )
        d.ellipse( ( 232, 322, 280, 370 ), fill=0 )

    ivory, ochre, red, blue, green = ( 236, 232, 214 ), ( 240, 140, 52 ), ( 232, 104, 78 ), ( 140, 196, 236 ), ( 150, 206, 112 )
    for role, draw, k in ( ( "druckkammer", suits, ivory ), ( "hautschleuse", hatch, ochre ), ( "werkzeugausgabe", spanner, ivory ),
                           ( "kuehlerfeld", fins, ochre ), ( "kuehlstand", valve, blue ), ( "schweisserhuette", torch, red ),
                           ( "kabellager", drum_, ivory ), ( "antennenwald", dishsign, ivory ), ( "funkrelais", waves, green ),
                           ( "fuellstand", bottle, blue ), ( "raupengleis", railcar, ochre ), ( "klammerplatz", clamp, ochre ),
                           ( "kranausleger", cranearm, ochre ), ( "hafenwacht", anchorsign, blue ), ( "wartekai", warnmast, red ) ):
        sign( role, draw, k )
    sign( "liegeplatz", hall )


def kael_places():
    """At Kael: the dose counter (the account one may not read), the portions, the ring of coils with one dead, the
    spectrum of what flows."""
    s = Screen( 384, 256, 0, ( 8, 22, 14 ) )
    s.text( 192, 62, "4471", PALE, 62, True )
    s.bars( 30, 110, 354, 190, 16, GREEN, RED )
    s.box( 30, 204, 354, 232, fill=( 70, 16, 12 ), line=RED, width=3, r=4 )
    for i in range( 6 ):
        s.box( 46 + i * 50, 212, 78 + i * 50, 224, fill=( 160, 50, 36 ) )
    s.box( 3, 3, 380, 252, line=( 34, 92, 70 ), width=3, r=6 )
    s.save( "display_dose11" )

    s = Screen( 320, 180, 0, ( 30, 22, 10 ) )
    for i in range( 3 ):
        y = 22 + i * 52
        s.ring( 40, y + 18, 18, line=AMBER, width=3 )
        s.text( 76, y, "%d" % ( 3 - i ), PALE, 34 )
        s.bars( 130, y, 296, y + 36, 8, AMBER, RED )
    s.save( "display_portion11" )

    s = Screen( 768, 400, 32 )
    s.ring( 384, 200, 170, 150, line=DIM, width=4 )
    for i in range( 14 ):
        a = i * 6.2832 / 14
        x, y = 384 + 170 * math.cos( a ), 200 + 150 * math.sin( a )
        k = RED if i == 4 else ( AMBER if i == 5 else CYAN )
        s.ring( x, y, 22, line=k, width=6 )
        if i != 4:
            s.line( [( x, y ), ( 384 + 36 * math.cos( a ), 200 + 32 * math.sin( a ) )], ( 140, 70, 30 ), 2 )
    s.ring( 384, 200, 32, fill=( 250, 110, 40 ) )
    s.rows( 30, 30, 160, 130, 6, DIM )
    s.bars( 620, 250, 740, 370, 6, CYAN, RED )
    s.box( 3, 3, 764, 396, line=DIM, width=3, r=8 )
    s.save( "display_coils11" )

    s = Screen( 384, 232, 32 )
    pts = []
    for i in range( 120 ):
        v = 0.18 + 0.05 * s.rng.random()
        for c, h, w in ( ( 24, 0.8, 4 ), ( 56, 0.45, 3 ), ( 92, 0.62, 5 ) ):
            v += h * math.exp( -( ( i - c ) / w ) ** 2 )
        pts.append( ( 14 + i * 3, 214 - 190 * min( v, 1.0 ) ) )
    s.line( pts, AMBER, 3 )
    s.text( 262, 24, "T-1207", PALE, 28 )
    s.box( 3, 3, 380, 228, line=DIM, width=3, r=6 )
    s.save( "display_spek11" )


def kael_signs():
    """At the doors of the star lifter."""
    def hall( d ):
        d.line( ( 110, 402, 380, 132 ), fill=255, width=46 )
        poly( d, [( 350, 100 ), ( 428, 84 ), ( 412, 162 )] )
        for c in ( ( 170, 210 ), ( 302, 342 ) ):
            d.ellipse( ( c[0] - 52, c[1] - 52, c[0] + 52, c[1] + 52 ), outline=255, width=26 )

    def badgegate( d ):
        d.rectangle( ( 92, 100, 132, 430 ), fill=255 )
        d.rectangle( ( 380, 100, 420, 430 ), fill=255 )
        d.rectangle( ( 92, 84, 420, 124 ), fill=255 )
        d.rounded_rectangle( ( 190, 190, 322, 360 ), 14, outline=255, width=22 )
        d.rectangle( ( 220, 270, 292, 330 ), fill=255 )

    def shower( d ):
        d.arc( ( 130, 90, 382, 300 ), 180, 360, fill=255, width=34 )
        for i in range( 5 ):
            for j in range( 3 ):
                d.ellipse( ( 146 + i * 50, 240 + j * 64 + ( i % 2 ) * 20, 174 + i * 50, 278 + j * 64 + ( i % 2 ) * 20 ), fill=255 )

    def slats( d ):
        for y in ( 100, 164, 228 ):
            d.rectangle( ( 100, y, 412, y + 40 ), fill=255 )
        d.rounded_rectangle( ( 100, 310, 412, 420 ), 20, outline=255, width=24 )
        d.ellipse( ( 130, 336, 190, 396 ), fill=255 )

    def trayhatch( d ):
        d.rectangle( ( 110, 100, 402, 270 ), outline=255, width=28 )
        d.rectangle( ( 82, 300, 430, 340 ), fill=255 )
        for x in ( 130, 226, 322 ):
            d.rounded_rectangle( ( x, 366, x + 66, 410 ), 8, fill=255 )

    def doseread( d ):
        d.arc( ( 110, 80, 402, 372 ), 180, 360, fill=255, width=46 )
        d.rounded_rectangle( ( 84, 290, 428, 340 ), 20, fill=255 )
        d.rectangle( ( 130, 340, 166, 430 ), fill=255 )
        d.rectangle( ( 346, 340, 382, 430 ), fill=255 )

    def bigcoil( d ):
        d.arc( ( 80, 110, 432, 462 ), 180, 360, fill=255, width=70 )
        for i in range( 7 ):
            a = math.pi * ( 1 + ( i + 0.5 ) / 7 )
            d.line( ( 256 + 100 * math.cos( a ), 286 + 100 * math.sin( a ), 256 + 184 * math.cos( a ), 286 + 184 * math.sin( a ) ), fill=0, width=14 )
        d.rectangle( ( 60, 310, 452, 350 ), fill=255 )

    def cans( d ):
        for x in ( 112, 222, 332 ):
            d.rounded_rectangle( ( x, 150, x + 70, 420 ), 16, fill=255 )
            d.rectangle( ( x + 26, 92, x + 44, 156 ), fill=255 )
        d.rectangle( ( 138, 84, 376, 104 ), fill=255 )

    def coilctl( d ):
        d.ellipse( ( 96, 96, 416, 416 ), outline=255, width=20 )
        for i in range( 8 ):
            a = i * math.pi / 4
            x, y = 256 + 160 * math.cos( a ), 256 + 160 * math.sin( a )
            d.ellipse( ( x - 36, y - 36, x + 36, y + 36 ), fill=255 )
        d.ellipse( ( 206, 206, 306, 306 ), fill=255 )

    def beams( d ):
        for x in ( 120, 226, 332 ):
            d.rounded_rectangle( ( x, 270, x + 60, 430 ), 14, fill=255 )
            d.line( ( x + 30, 270, x + 30, 80 ), fill=255, width=16 )

    def hexmirror( d ):
        poly( d, [( 256 + 170 * math.cos( i * math.pi / 3 ), 256 + 170 * math.sin( i * math.pi / 3 ) ) for i in range( 6 )] )
        d.line( ( 170, 320, 300, 150 ), fill=0, width=34 )
        d.line( ( 232, 350, 330, 220 ), fill=0, width=16 )

    def fan( d ):
        d.ellipse( ( 90, 90, 422, 422 ), outline=255, width=28 )
        for i in range( 4 ):
            d.pieslice( ( 134, 134, 378, 378 ), i * 90 + 10, i * 90 + 56, fill=255 )
        d.ellipse( ( 226, 226, 286, 286 ), fill=255 )

    def corebench( d ):
        d.ellipse( ( 196, 110, 316, 230 ), fill=255 )
        d.rectangle( ( 196, 220, 316, 280 ), fill=255 )
        d.rectangle( ( 80, 300, 432, 340 ), fill=255 )
        for x in ( 110, 376 ):
            d.rectangle( ( x, 340, x + 30, 430 ), fill=255 )
        d.line( ( 100, 280, 150, 130, 220, 100 ), fill=255, width=18, joint="curve" )

    def funnelsign( d ):
        poly( d, [( 84, 90 ), ( 300, 216 ), ( 300, 296 ), ( 84, 422 )] )
        poly( d, [( 130, 160 ), ( 270, 240 ), ( 270, 272 ), ( 130, 352 )], 0 )
        d.rectangle( ( 290, 232, 446, 280 ), fill=255 )
        d.rectangle( ( 40, 240, 230, 272 ), fill=255 )

    def prism( d ):
        poly( d, [( 200, 130 ), ( 300, 320 ), ( 100, 320 )] )
        d.line( ( 40, 270, 170, 230 ), fill=255, width=18 )
        for y in ( 180, 250, 320, 390 ):
            d.line( ( 260, 230, 452, y ), fill=255, width=18 )

    def slabs( d ):
        for x in ( 100, 180, 260, 340 ):
            d.rounded_rectangle( ( x, 120, x + 58, 400 ), 8, fill=255 )
        d.rectangle( ( 80, 404, 432, 436 ), fill=255 )

    ivory, ochre, red, blue, green = ( 236, 232, 214 ), ( 240, 140, 52 ), ( 232, 104, 78 ), ( 140, 196, 236 ), ( 150, 206, 112 )
    for role, draw, k in ( ( "dosisschleuse", badgegate, green ), ( "anzugwaesche", shower, blue ), ( "abschirmlager", slabs, ivory ),
                           ( "bleikojen", slats, ivory ), ( "durchreiche", trayhatch, ivory ), ( "dosisrevier", doseread, green ),
                           ( "spulenring", bigcoil, ochre ), ( "kondensatorbank", cans, blue ), ( "spulensteuerung", coilctl, blue ),
                           ( "laserdeck", beams, red ), ( "spiegelwerkstatt", hexmirror, ivory ), ( "kuehlanlage", fan, blue ),
                           ( "einbauwerk", corebench, ochre ), ( "sammeltrichter", funnelsign, red ), ( "spektrometer", prism, ivory ) ):
        sign( role, draw, k )
    sign( "lanzenhalle", hall )


def stream_places():
    """In the ore stream: the container's plate (its number), the class's last board, the mass read, the gate's verdict."""
    s = Screen( 384, 180, 0, ( 40, 42, 46 ) )
    s.text( 192, 64, "88 412", ( 236, 232, 214 ), 74, True )
    s.bars( 30, 116, 354, 162, 30, ( 220, 214, 190 ) )
    s.save( "display_cont22", 4 )

    s = Screen( 512, 208, 0, ( 24, 60, 48 ) )
    chalk = ( 222, 224, 210 )
    for i in range( 4 ):
        s.line( [( 26 + j * 12, 36 + i * 42 + s.rng.uniform( -3, 3 ) ) for j in range( s.rng.randint( 12, 20 ) )], chalk, 3 )
    s.ring( 390, 92, 46, line=( 246, 200, 90 ), width=4 )
    for i in range( 10 ):
        a = i * 0.628
        s.line( [( 390 + 56 * math.cos( a ), 92 + 56 * math.sin( a ) ), ( 390 + 74 * math.cos( a ), 92 + 74 * math.sin( a ) )], ( 246, 200, 90 ), 4 )
    s.line( [( 300, 190 ), ( 340, 156 ), ( 382, 190 ), ( 300, 190 )], chalk, 3 )
    s.line( [( 420, 190 ), ( 420, 156 ), ( 460, 156 ), ( 460, 190 )], chalk, 3 )
    s.box( 3, 3, 508, 204, line=( 130, 128, 116 ), width=5 )
    s.save( "display_class22", 4 )

    s = Screen( 384, 170, 0, ( 14, 20, 26 ) )
    s.text( 192, 66, "31,4 t", AMBER, 72, True )
    s.bars( 24, 112, 360, 156, 20, CYAN, RED )
    s.save( "display_mass22" )

    s = Screen( 640, 128, 0, ( 20, 18, 14 ) )
    for i in range( 8 ):
        x = 30 + i * 74
        k = RED if i == 5 else ( 245, 208, 74 )
        s.d.polygon( [( px * 2, py * 2 ) for px, py in ( ( x, 30 ), ( x + 40, 64 ), ( x, 98 ), ( x + 14, 64 ) )], fill=k )
    s.save( "display_sort22" )


def stream_signs():
    """At the containers of the stream."""
    def hall( d ):
        d.arc( ( 90, 80, 422, 412 ), 20, 160, fill=255, width=44 )
        for x in ( 110, 402 ):
            d.line( ( x, 300, x, 140 ), fill=255, width=40 )
        d.rounded_rectangle( ( 200, 170, 312, 282 ), 16, fill=255 )

    def rig( d ):
        d.rounded_rectangle( ( 190, 100, 322, 300 ), 40, fill=255 )
        for x in ( 130, 340 ):
            d.rounded_rectangle( ( x, 140, x + 42, 280 ), 18, fill=255 )
            poly( d, [( x, 300 ), ( x + 42, 300 ), ( x + 21, 420 )] )

    def blocks( d ):
        for x, y in ( ( 90, 270 ), ( 262, 270 ), ( 176, 110 ) ):
            poly( d, [( x, y + 40 ), ( x + 40, y ), ( x + 160, y ), ( x + 160, y + 110 ), ( x + 120, y + 150 ), ( x, y + 150 )] )
            d.line( ( x, y + 40, x + 120, y + 40, x + 160, y ), fill=0, width=10 )

    def netted( d ):
        poly( d, [( 80, 400 ), ( 180, 180 ), ( 256, 130 ), ( 340, 190 ), ( 432, 400 )] )
        for x in range( 100, 430, 64 ):
            d.line( ( x, 120, x + 40, 400 ), fill=0, width=10 )
        for y in ( 240, 320 ):
            d.line( ( 60, y, 450, y ), fill=0, width=10 )

    def embers( d ):
        poly( d, [( 100, 290 ), ( 412, 290 ), ( 370, 420 ), ( 142, 420 )] )
        for x, h in ( ( 150, 90 ), ( 256, 190 ), ( 362, 120 ) ):
            poly( d, [( x - 40, 270 ), ( x, 270 - h ), ( x + 40, 270 )] )

    def spill( d ):
        poly( d, [( 90, 150 ), ( 250, 90 ), ( 310, 260 ), ( 150, 320 )] )
        for i, ( x, y ) in enumerate( ( ( 300, 320 ), ( 360, 350 ), ( 410, 400 ), ( 310, 400 ), ( 240, 390 ) ) ):
            r = 24 + i % 3 * 8
            d.ellipse( ( x - r, y - r, x + r, y + r ), fill=255 )

    def sofa( d ):
        d.rounded_rectangle( ( 110, 170, 402, 300 ), 40, fill=255 )
        d.rounded_rectangle( ( 80, 270, 432, 370 ), 30, fill=255 )
        for x in ( 110, 380 ):
            d.rectangle( ( x, 370, x + 22, 420 ), fill=255 )

    def vice( d ):
        d.line( ( 140, 372, 310, 202 ), fill=255, width=46 )
        d.ellipse( ( 260, 120, 390, 250 ), outline=255, width=42 )
        d.rounded_rectangle( ( 100, 90, 250, 150 ), 14, fill=255 )
        d.line( ( 174, 140, 390, 420 ), fill=255, width=34 )

    def bike( d ):
        for x in ( 150, 362 ):
            d.ellipse( ( x - 78, 252, x + 78, 408 ), outline=255, width=24 )
        d.line( ( 150, 330, 220, 190, 340, 200, 256, 330, 150, 330 ), fill=255, width=22, joint="curve" )
        d.line( ( 362, 330, 325, 140, 380, 130 ), fill=255, width=22, joint="curve" )
        d.line( ( 185, 180, 255, 180 ), fill=255, width=26 )
        d.line( ( 220, 190, 256, 330 ), fill=255, width=22 )

    def lockers( d ):
        for x in ( 100, 210, 320 ):
            d.rectangle( ( x, 90, x + 92, 420 ), fill=255 )
            for y in ( 130, 160 ):
                d.rectangle( ( x + 20, y, x + 72, y + 14 ), fill=0 )
            d.ellipse( ( x + 62, 260, x + 78, 276 ), fill=0 )

    def mirrorsign( d ):
        d.arc( ( 90, 60, 422, 392 ), 20, 160, fill=255, width=44 )
        d.line( ( 256, 376, 256, 90 ), fill=255, width=16 )
        d.rectangle( ( 196, 400, 316, 440 ), fill=255 )
        d.line( ( 256, 92, 400, 150 ), fill=255, width=16 )

    def scales_( d ):
        d.ellipse( ( 136, 80, 376, 320 ), outline=255, width=28 )
        d.line( ( 256, 200, 320, 140 ), fill=255, width=20 )
        for y in ( 344, 380, 416 ):
            d.line( ( 160, y, 352, y - 18 ), fill=255, width=18 )

    def tent( d ):
        poly( d, [( 256, 100 ), ( 440, 390 ), ( 72, 390 )] )
        poly( d, [( 256, 230 ), ( 330, 390 ), ( 182, 390 )], 0 )
        d.ellipse( ( 236, 330, 276, 380 ), fill=255 )

    def claws( d ):
        for s in ( -1, 1 ):
            d.line( ( 256 + s * 200, 420, 256 + s * 190, 140, 256 + s * 60, 130 ), fill=255, width=36, joint="curve" )
            d.line( ( 256 + s * 66, 130, 256 + s * 40, 220 ), fill=255, width=26 )
        d.rectangle( ( 196, 220, 316, 300 ), fill=255 )

    def arch( d ):
        d.rectangle( ( 90, 90, 140, 420 ), fill=255 )
        d.rectangle( ( 372, 90, 422, 420 ), fill=255 )
        d.rectangle( ( 90, 90, 422, 150 ), fill=255 )
        poly( d, [( 180, 220 ), ( 300, 290 ), ( 180, 360 )] )
        d.rectangle( ( 316, 270, 350, 310 ), fill=255 )

    ivory, ochre, red, blue, green = ( 236, 232, 214 ), ( 245, 208, 74 ), ( 232, 104, 78 ), ( 140, 196, 236 ), ( 150, 206, 112 )
    for role, draw, k in ( ( "kapercontainer", rig, ochre ), ( "rohblockbehaelter", blocks, ivory ), ( "netzbehaelter", netted, ivory ),
                           ( "schlackebehaelter", embers, red ), ( "kippbehaelter", spill, ochre ), ( "wohnbehaelter", sofa, ivory ),
                           ( "werkstattbehaelter", vice, ivory ), ( "spielbehaelter", bike, red ), ( "schulbehaelter", lockers, blue ),
                           ( "leitspiegel", mirrorsign, red ), ( "massewaage", scales_, ochre ), ( "blinderbehaelter", tent, green ),
                           ( "fangarme", claws, red ), ( "sortiertor", arch, ochre ) ):
        sign( role, draw, k )
    sign( "fangstation", hall )


def drowned_places():
    """The drowned quarter: the water marks' gauge, the taxi's sign, the shops' signs, the pumps' plates, the child's
    picture (a ball, in it a fish with legs), the order to hold the level."""
    s = Screen( 256, 96, 0, ( 20, 24, 26 ) )
    for i in range( 17 ):
        s.line( [( 16 + i * 14, 62 ), ( 16 + i * 14, 80 if i % 4 else 90 )], PALE, 3 )
    s.text( 128, 30, "1.6  2.4", CYAN, 36, True )
    s.save( "display_pegel4", 6 )

    s = Screen( 256, 72, 0, ( 40, 30, 8 ) )
    s.ring( 40, 36, 20, line=AMBER, width=5 )
    s.line( [( 26, 36 ), ( 54, 36 )], AMBER, 5 )
    s.text( 158, 36, "47-B", AMBER, 46, True )
    s.save( "display_taxi4", 6 )

    for i, ( k, what ) in enumerate( ( ( AMBER, "bowl" ), ( CYAN, "fish" ), ( GREEN, "shirt" ) ) ):
        s = Screen( 384, 72, 0, ( 18, 22, 26 ) )
        s.box( 4, 4, 380, 68, line=k, width=3, r=8 )
        if what == "bowl":
            s.d.pieslice( ( 40 * 2, 6 * 2, 96 * 2, 58 * 2 ), 0, 180, fill=k )
        elif what == "fish":
            s.ring( 68, 36, 28, 16, fill=k )
            s.d.polygon( [( 92 * 2, 36 * 2 ), ( 116 * 2, 18 * 2 ), ( 116 * 2, 54 * 2 )], fill=k )
        else:
            s.d.polygon( [( x * 2, y * 2 ) for x, y in ( ( 46, 18 ), ( 62, 12 ), ( 76, 12 ), ( 92, 18 ), ( 86, 34 ), ( 80, 30 ), ( 80, 58 ), ( 58, 58 ), ( 58, 30 ), ( 52, 34 ) )], fill=k )
        s.rows( 136, 18, 360, 58, 3, k )
        s.save( "display_laden4_%d" % i, 6 )

    s = Screen( 192, 112, 0, ( 16, 22, 24 ) )
    s.text( 96, 34, "P-4", PALE, 38, True )
    s.bars( 24, 62, 168, 102, 8, DIM, RED )
    s.save( "display_pumpe4", 6 )

    s = Screen( 448, 344, 0, ( 224, 226, 214 ) )   # a child's crayons on foil
    s.ring( 224, 172, 140, line=( 40, 120, 200 ), width=9 )
    s.ring( 224, 172, 128, line=( 90, 170, 220 ), width=4 )
    s.ring( 216, 156, 62, 36, fill=( 238, 120, 40 ) )
    s.d.polygon( [( 270 * 2, 156 * 2 ), ( 322 * 2, 118 * 2 ), ( 322 * 2, 196 * 2 )], fill=( 238, 120, 40 ) )
    s.ring( 186, 146, 9, fill=( 20, 30, 40 ) )
    for x in ( 196, 244 ):
        s.line( [( x, 190 ), ( x - 12, 236 ), ( x + 14, 240 )], ( 200, 60, 40 ), 9 )
    for x, y in ( ( 130, 120 ), ( 310, 232 ), ( 300, 90 ) ):
        s.ring( x, y, 11, line=( 40, 120, 200 ), width=4 )
    for i in range( 8 ):   # her letters: blocks of crayon
        s.box( 66 + i * 40, 320, 94 + i * 40, 338, fill=( 40, 100, 60 ), r=4 )
    s.save( "display_kinderbild4", 14 )

    s = Screen( 768, 308, 32 )   # the order: the level, held at its line
    for i in range( 6 ):
        x = 40 + i * 90
        s.box( x, 40, x + 54, 250, line=DIM, width=3, r=6 )
        s.box( x + 6, 118, x + 48, 244, fill=( 24, 110, 130 ) )
    s.line( [( 20, 118 ), ( 580, 118 )], RED, 6 )
    s.d.polygon( [( 596 * 2, 118 * 2 ), ( 628 * 2, 100 * 2 ), ( 628 * 2, 136 * 2 )], fill=RED )
    s.text( 690, 118, "2.4", RED, 54, True )
    s.box( 632, 190, 748, 260, line=RED, width=5, r=10 )
    s.box( 660, 208, 720, 244, fill=RED, r=4 )
    s.rows( 40, 266, 560, 298, 2, DIM )
    s.save( "display_pegelbefehl" )


def drowned_signs():
    def line( d, *pts, w=26, fill=255 ):
        d.line( [c for q in pts for c in q], fill=fill, width=w, joint="curve" )

    def box( d, *a, r=14, fill=255 ):
        d.rounded_rectangle( a, r, fill=fill )

    def ring( d, x, y, r, w=26 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=w )

    def ball( d, x, y, r, fill=255 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=fill )

    def waves( d, y, w=26 ):
        for x0 in ( 90, 256 ):
            d.arc( ( x0, y - 40, x0 + 90, y + 40 ), 0, 180, fill=255, width=w )
            d.arc( ( x0 + 80, y - 40, x0 + 170, y + 40 ), 180, 360, fill=255, width=w )

    def lock( d ):
        ring( d, 256, 196, 110 )
        for a in range( 4 ):
            c, q = math.cos( a * math.pi / 4 ) * 110, math.sin( a * math.pi / 4 ) * 110
            line( d, ( 256 - c, 196 - q ), ( 256 + c, 196 + q ), w=18 )
        waves( d, 390 )

    def helmet( d ):
        ring( d, 256, 216, 130, 34 )
        ring( d, 256, 216, 62 )
        box( d, 130, 352, 382, 412 )

    def gear_store( d ):
        for x in ( 130, 226, 322 ):
            box( d, x, 130, x + 64, 390 )
            ball( d, x + 32, 110, 30 )

    def shop( d ):
        d.polygon( [( 90, 180 ), ( 140, 96 ), ( 372, 96 ), ( 422, 180 )], fill=255 )
        for y in ( 214, 262 ):
            box( d, 120, y, 392, y + 30 )
        waves( d, 380 )

    def bowl( d ):
        d.pieslice( ( 110, 100, 402, 400 ), 0, 180, fill=255 )
        line( d, ( 180, 120 ), ( 330, 220 ), w=20 )
        line( d, ( 240, 100 ), ( 360, 200 ), w=20 )

    def counter( d ):
        box( d, 100, 130, 412, 190 )
        box( d, 130, 190, 382, 340 )
        for x in ( 180, 256, 332 ):
            box( d, x - 22, 232, x + 22, 300, fill=0 )

    def shirts( d ):
        line( d, ( 80, 130 ), ( 432, 130 ), w=16 )
        d.polygon( [( 150, 140 ), ( 110, 210 ), ( 150, 228 ), ( 164, 204 ), ( 164, 380 ), ( 252, 380 ), ( 252, 204 ), ( 266, 228 ), ( 306, 210 ), ( 266, 140 )], fill=255 )
        box( d, 322, 140, 410, 340 )

    def bed( d ):
        box( d, 90, 230, 422, 300 )
        box( d, 90, 160, 130, 340 )
        box( d, 140, 196, 220, 236 )
        waves( d, 400 )

    def fish( d ):
        ring( d, 256, 256, 180, 20 )
        d.ellipse( ( 150, 190, 312, 300 ), fill=255 )
        d.polygon( [( 296, 245 ), ( 380, 190 ), ( 380, 300 )], fill=255 )
        ball( d, 190, 232, 14, 0 )
        for x in ( 200, 260 ):
            line( d, ( x, 292 ), ( x - 14, 360 ), ( x + 20, 364 ), w=18 )

    def basin( d ):
        d.pieslice( ( 110, 150, 402, 370 ), 0, 180, fill=255 )
        line( d, ( 256, 260 ), ( 256, 120 ), ( 330, 120 ), w=28 )
        for y in ( 172, 216 ):
            ball( d, 330, y, 14 )

    def stairs( d ):
        for i in range( 5 ):
            box( d, 92 + i * 66, 374 - i * 56, 158 + i * 66, 420, r=4 )
        line( d, ( 100, 290 ), ( 390, 60 ), w=18 )

    def coil( d ):
        for i in range( 5 ):
            line( d, ( 130 + i * 62, 120 ), ( 130 + i * 62, 390 ), w=30 )
        line( d, ( 100, 190 ), ( 412, 190 ), w=20 )
        line( d, ( 100, 320 ), ( 412, 320 ), w=20 )

    def cratefloat( d ):
        for x, y in ( ( 100, 100 ), ( 290, 170 ), ( 150, 290 ) ):
            box( d, x, y, x + 120, y + 110 )
            line( d, ( x, y ), ( x + 120, y + 110 ), w=14, fill=0 )

    def pumps( d ):
        for x in ( 100, 214, 328 ):
            box( d, x, 190, x + 86, 410 )
            box( d, x + 18, 110, x + 68, 182 )
        line( d, ( 143, 110 ), ( 143, 80 ), ( 371, 80 ), ( 371, 110 ), w=18 )

    def wheel( d ):
        ring( d, 256, 256, 160, 36 )
        for a in range( 3 ):
            c, q = math.cos( a * math.pi / 3 ) * 160, math.sin( a * math.pi / 3 ) * 160
            line( d, ( 256 - c, 256 - q ), ( 256 + c, 256 + q ), w=26 )
        ball( d, 256, 256, 44 )

    def arms( d ):
        line( d, ( 120, 380 ), ( 340, 160 ), w=48 )
        line( d, ( 330, 120 ), ( 390, 180 ), w=30 )
        for x, y in ( ( 380, 90 ), ( 424, 134 ), ( 420, 70 ) ):
            ball( d, x, y, 14 )

    def level( d ):
        box( d, 130, 80, 230, 420 )
        d.rectangle( ( 150, 100, 210, 230 ), fill=0 )
        line( d, ( 100, 230 ), ( 420, 230 ), w=22 )
        d.polygon( [( 300, 230 ), ( 400, 180 ), ( 400, 280 )], fill=255 )

    def gates( d ):
        for x in ( 90, 270 ):
            box( d, x, 130, x + 152, 420 )
            for y in ( 200, 280, 350 ):
                d.rectangle( ( x, y, x + 152, y + 18 ), fill=0 )
            ring( d, x + 76, 96, 40, 18 )

    teal, amber, ivory = ( 126, 224, 208 ), ( 240, 180, 90 ), ( 232, 236, 224 )
    for role, draw, k in (
            ( "trockenschleuse", lock, amber ), ( "taucherposten", helmet, teal ), ( "geraetekammer", gear_store, ivory ),
            ( "ladengasse", shop, teal ), ( "nudelkueche", bowl, amber ), ( "kiosk", counter, ivory ), ( "waschgasse", shirts, teal ),
            ( "wohnung", bed, ivory ), ( "kinderzimmer", fish, amber ), ( "waschraum", basin, teal ), ( "treppenhaus", stairs, ivory ),
            ( "tauscherhalle", coil, teal ), ( "kaltlager", cratefloat, teal ), ( "pumpensaeulen", pumps, amber ),
            ( "radwand", wheel, amber ), ( "abschoepferlager", arms, ivory ), ( "leitpult", level, amber ), ( "pumpenhalle", gates, teal ) ):
        sign( role, draw, k )


def net_places():
    """The net's memories: the menu with Wednesday twice, the moons of the Rim all the same, the note on the fridge,
    platform zero, a departure board with one line over and over, the shift clock, strokes."""
    back, blue, rose = ( 10, 14, 40 ), ( 140, 190, 255 ), ( 255, 120, 214 )
    s = Screen( 768, 216, 0, back )
    for i, day in enumerate( "MO DI MI MI MI".split() ):
        x = 20 + i * 150
        s.box( x, 12, x + 130, 204, line=rose if i == 2 else blue, width=3, r=10 )
        s.text( x + 65, 40, day, PALE, 36, True )
        s.rows( x + 12, 76, x + 118, 188, 6, rose if i > 1 else blue )
    s.save( "display_netmenu" )

    s = Screen( 768, 268, 0, back )
    for i in range( 5 ):
        for j in range( 2 ):
            x, y = 80 + i * 150, 70 + j * 118
            s.ring( x, y, 46, line=rose if ( i, j ) == ( 3, 1 ) else blue, width=4 )
            for dx, dy, r in ( ( -14, -12, 10 ), ( 16, 6, 14 ), ( -6, 20, 6 ) ):
                s.ring( x + dx, y + dy, r, line=blue, width=2 )
            s.line( [( x - 66, y + 16 ), ( x + 66, y - 16 )], DIM, 2 )
    s.line( [( 20, 252 ), ( 748, 252 )], PALE, 4 )
    s.save( "display_netmonde" )

    s = Screen( 192, 160, 0, ( 222, 226, 240 ) )
    s.ring( 50, 34, 8, fill=( 230, 60, 150 ) )
    s.box( 42, 60, 92, 128, line=( 40, 60, 130 ), width=5, r=6 )
    s.box( 52, 44, 82, 62, fill=( 40, 60, 130 ) )
    for y in ( 66, 92, 118 ):
        s.line( [( 108, y ), ( 176, y - 4 )], ( 40, 60, 130 ), 6 )
    s.line( [( 108, 138 ), ( 150, 138 )], ( 230, 60, 150 ), 8 )
    s.save( "display_netmilch", 6 )

    s = Screen( 256, 110, 0, back )
    s.box( 6, 6, 250, 104, line=blue, width=4, r=8 )
    s.text( 70, 55, "0", PALE, 70, True )
    s.text( 180, 55, "0:00", rose, 46, True )
    s.save( "display_netgleis", 6 )

    s = Screen( 896, 276, 0, back )
    for i in range( 6 ):
        y = 14 + i * 43
        k = rose if i == 3 else blue
        s.text( 24, y, "0:00", k, 32 )
        s.text( 140, y, "\u2192 0", PALE, 32 )
        for x in range( 260, 700, 46 ):
            s.box( x, y + 6, x + 36, y + 30, fill=DIM, r=2 )
        s.text( 730, y, "+30 a", k, 30 )
    s.save( "display_netabfahrt" )

    s = Screen( 384, 128, 0, back )
    s.text( 96, 64, "3.1", PALE, 52, True )
    s.line( [( 192, 18 ), ( 192, 110 )], blue, 4 )
    s.text( 288, 64, "30", rose, 56, True )
    s.save( "display_netschicht", 6 )

    s = Screen( 512, 128, 0, back )
    for g in range( 6 ):
        x = 30 + g * 82
        for i in range( 4 ):
            s.line( [( x + i * 12, 24 ), ( x + i * 12, 104 )], PALE, 5 )
        if g < 5:
            s.line( [( x - 10, 90 ), ( x + 48, 36 )], rose, 5 )
    s.save( "display_netzaehlen", 8 )


def net_signs():
    def line( d, *pts, w=24, fill=255 ):
        d.line( [c for q in pts for c in q], fill=fill, width=w, joint="curve" )

    def box( d, *a, r=14, fill=255 ):
        d.rounded_rectangle( a, r, fill=fill )

    def frame( d, x0, y0, x1, y1, w=22 ):
        d.rounded_rectangle( ( x0, y0, x1, y1 ), 12, outline=255, width=w )

    def ring( d, x, y, r, w=24 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=w )

    def ball( d, x, y, r, fill=255 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=fill )

    def table( d ):
        box( d, 90, 250, 422, 286 )
        for x in ( 110, 372 ):
            box( d, x, 286, x + 30, 400 )
        ring( d, 256, 180, 46, 16 )
        line( d, ( 340, 130 ), ( 340, 232 ), w=16 )

    def tray( d ):
        for i in range( 3 ):
            frame( d, 90 + i * 36, 120 + i * 90, 350 + i * 36, 180 + i * 90, 18 )

    def shelf( d ):
        for y in ( 170, 280, 390 ):
            box( d, 90, y, 422, y + 22 )
        for x, y in ( ( 120, 100 ), ( 260, 210 ), ( 150, 320 ) ):
            box( d, x, y, x + 80, y + 68 )

    def desks( d ):
        for x in ( 90, 292 ):
            for y in ( 120, 300 ):
                box( d, x, y, x + 130, y + 36 )
                box( d, x + 40, y + 56, x + 90, y + 100 )

    def board( d ):
        frame( d, 80, 90, 432, 340, 26 )
        ring( d, 200, 210, 58, 16 )
        ring( d, 330, 240, 30, 14 )
        line( d, ( 120, 390 ), ( 392, 390 ), w=20 )

    def lamp( d ):
        d.polygon( [( 150, 300 ), ( 200, 180 ), ( 312, 180 ), ( 362, 300 )], fill=255 )
        line( d, ( 256, 180 ), ( 256, 80 ), w=16 )
        ball( d, 256, 340, 30 )

    def fridge( d ):
        for x in ( 110, 272 ):
            frame( d, x, 90, x + 130, 420, 20 )
            line( d, ( x, 220 ), ( x + 130, 220 ), w=14 )
            line( d, ( x + 32, 270 ), ( x + 32, 340 ), w=18 )

    def kettle( d ):
        ball( d, 256, 300, 110 )
        box( d, 190, 300, 322, 410 )
        line( d, ( 350, 280 ), ( 420, 200 ), w=30 )
        d.arc( ( 176, 110, 336, 260 ), 180, 360, fill=255, width=26 )

    def doors( d ):
        for x in ( 90, 230, 370 ):
            frame( d, x, 110, x + 80, 400, 18 )
            ball( d, x + 56, 260, 10 )

    def rails( d ):
        for x in ( 180, 332 ):
            line( d, ( x, 440 ), ( 256 + ( x - 256 ) * 0.35, 90 ), w=22 )
        for y, h in ( ( 130, 44 ), ( 210, 62 ), ( 300, 84 ), ( 400, 110 ) ):
            line( d, ( 256 - h, y ), ( 256 + h, y ), w=18 )

    def bench( d ):
        box( d, 90, 270, 422, 300 )
        box( d, 90, 190, 422, 232 )
        for x in ( 120, 372 ):
            box( d, x, 300, x + 26, 390 )

    def case( d ):
        box( d, 100, 190, 412, 390, r=30 )
        d.arc( ( 196, 110, 316, 250 ), 180, 360, fill=255, width=24 )
        d.rectangle( ( 100, 262, 412, 282 ), fill=0 )

    def clock( d ):
        ring( d, 256, 256, 170, 30 )
        for a in range( 12 ):
            c, q = math.cos( a * math.pi / 6 ), math.sin( a * math.pi / 6 )
            line( d, ( 256 + c * 110, 256 + q * 110 ), ( 256 + c * 132, 256 + q * 132 ), w=14 )

    def card( d ):
        frame( d, 140, 80, 372, 440, 22 )
        for y in ( 180, 240, 300, 360 ):
            line( d, ( 186, y ), ( 326, y ), w=18 )
        ball( d, 256, 124, 18 )

    def names( d ):
        for i, x in enumerate( ( 100, 216, 332 ) ):
            for k in range( 8 ):
                box( d, x, 90 + k * 44, x + 80 + ( ( i * 3 + k ) % 3 ) * 6, 110 + k * 44, r=4 )

    def strokes( d ):
        for x in ( 130, 200, 270, 340 ):
            line( d, ( x, 120 ), ( x, 390 ), w=30 )
        line( d, ( 90, 340 ), ( 400, 180 ), w=30 )

    def knot( d ):
        for a in range( 3 ):
            d.arc( ( 90, 190, 422, 320 ), 0, 360, fill=255, width=16 )
            d.arc( ( 190, 90, 320, 422 ), 0, 360, fill=255, width=16 )
        ball( d, 256, 256, 46 )

    blue, rose = ( 150, 196, 255 ), ( 255, 140, 220 )
    for role, draw, k in (
            ( "erinnerte_kantine", table, blue ), ( "ausgabetheke", tray, rose ), ( "vorratsraum", shelf, blue ),
            ( "klasse", desks, blue ), ( "tafelzimmer", board, blue ), ( "lehrerzimmer", lamp, rose ),
            ( "kuehlzeile", fridge, blue ), ( "familienkueche", kettle, rose ), ( "tuerenflur", doors, rose ),
            ( "bahnsteig_ohne_zug", rails, blue ), ( "wartehalle_gleis", bench, rose ), ( "fundbuero", case, blue ),
            ( "uhrenplatz", clock, blue ), ( "stempeluhr", card, rose ), ( "namenswand", names, blue ),
            ( "strichraum", strokes, rose ), ( "netzmitte", knot, rose ) ):
        sign( role, draw, k )


def kessel_places():
    """Kessel: the van's plate, the house numbers, the poster (a shield over a head, four thousand a month), the
    child's yellow boat."""
    s = Screen( 192, 96, 0, ( 22, 26, 34 ) )
    s.text( 96, 48, "D-7", AMBER, 54, True )
    s.save( "display_kessel_van", 6 )
    for n in ( 31, 32, 33 ):
        s = Screen( 160, 96, 0, ( 22, 40, 66 ) )
        s.box( 4, 4, 156, 92, line=PALE, width=4, r=8 )
        s.text( 80, 48, str( n ), PALE, 62, True )
        s.save( "display_haus%d" % n, 8 )
    s = Screen( 672, 392, 0, ( 14, 70, 108 ) )
    s.d.polygon( [( x * 2, y * 2 ) for x, y in ( ( 70, 40 ), ( 290, 40 ), ( 290, 210 ), ( 180, 330 ), ( 70, 210 ) )], fill=( 232, 240, 250 ) )
    s.ring( 180, 140, 46, fill=( 240, 188, 60 ) )
    s.box( 124, 196, 236, 250, fill=( 240, 188, 60 ), r=26 )
    s.text( 500, 100, "4000", ( 255, 214, 100 ), 120, True )
    s.text( 500, 190, "/ 30", PALE, 60, True )
    s.rows( 340, 240, 640, 350, 5, PALE )
    s.save( "display_kessel_werbung", 10 )
    s = Screen( 256, 212, 0, ( 236, 232, 214 ) )
    s.d.pieslice( ( 40 * 2, 60 * 2, 216 * 2, 190 * 2 ), 0, 180, fill=( 244, 190, 20 ) )
    s.line( [( 128, 124 ), ( 128, 30 )], ( 70, 60, 50 ), 6 )
    s.d.polygon( [( x * 2, y * 2 ) for x, y in ( ( 134, 34 ), ( 196, 100 ), ( 134, 100 ) )], fill=( 210, 60, 50 ) )
    for x in range( 16, 250, 40 ):
        s.d.arc( ( x * 2, 160 * 2, ( x + 40 ) * 2, 190 * 2 ), 0, 180, fill=( 50, 120, 200 ), width=10 )
    s.ring( 40, 40, 20, fill=( 246, 200, 40 ) )
    s.save( "display_kessel_boot", 6 )


def kessel_signs():
    def line( d, *pts, w=24, fill=255 ):
        d.line( [c for q in pts for c in q], fill=fill, width=w, joint="curve" )

    def box( d, *a, r=14, fill=255 ):
        d.rounded_rectangle( a, r, fill=fill )

    def ring( d, x, y, r, w=24 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=w )

    def ball( d, x, y, r, fill=255 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=fill )

    def van( d ):
        box( d, 80, 170, 330, 340 )
        box( d, 330, 230, 440, 340 )
        for x in ( 150, 370 ):
            ball( d, x, 360, 44 )

    def house( d ):
        d.polygon( [( 90, 240 ), ( 256, 90 ), ( 422, 240 )], fill=255 )
        box( d, 130, 240, 382, 420 )
        box( d, 226, 300, 286, 420, fill=0 )

    def boat( d ):
        d.pieslice( ( 100, 140, 412, 400 ), 0, 180, fill=255 )
        line( d, ( 256, 270 ), ( 256, 90 ), w=18 )
        d.polygon( [( 270, 100 ), ( 370, 220 ), ( 270, 220 )], fill=255 )

    def poster( d ):
        d.polygon( [( 120, 100 ), ( 392, 100 ), ( 392, 270 ), ( 256, 420 ), ( 120, 270 )], fill=255 )
        ball( d, 256, 220, 60, 0 )

    def table( d ):
        box( d, 80, 230, 432, 270 )
        for x in ( 110, 372 ):
            box( d, x, 270, x + 30, 410 )
        box( d, 200, 150, 312, 230 )

    def crane( d ):
        line( d, ( 120, 420 ), ( 150, 100 ), ( 362, 100 ), ( 392, 420 ), w=30 )
        line( d, ( 256, 100 ), ( 256, 250 ), w=14 )
        d.arc( ( 220, 240, 292, 320 ), 0, 270, fill=255, width=22 )

    def device( d ):
        ring( d, 256, 200, 100, 34 )
        for y in ( 170, 230 ):
            line( d, ( 166, y ), ( 346, y ), w=18 )
        box( d, 190, 330, 322, 410 )

    def child( d ):
        box( d, 140, 90, 372, 430, r=24 )
        box( d, 170, 130, 342, 260, fill=0 )
        d.pieslice( ( 200, 150, 312, 240 ), 0, 180, fill=255 )

    def bins( d ):
        for x in ( 90, 214 ):
            box( d, x, 200, x + 108, 400 )
            box( d, x - 8, 160, x + 116, 196 )
        ring( d, 400, 360, 46, 18 )
        line( d, ( 340, 380 ), ( 390, 260 ), ( 430, 250 ), w=18 )

    def jar( d ):
        box( d, 160, 180, 352, 420, r=40 )
        box( d, 190, 110, 322, 180 )

    def well( d ):
        box( d, 120, 300, 392, 400 )
        line( d, ( 256, 300 ), ( 256, 130 ), ( 360, 130 ), ( 360, 190 ), w=34 )

    amber, blue, ivory = ( 246, 188, 90 ), ( 170, 200, 236 ), ( 234, 232, 220 )
    for role, draw, k in (
            ( "ankunft_gasse", van, blue ), ( "hausnummern", house, ivory ), ( "bootsgarten", boat, amber ),
            ( "werbeplatz", poster, blue ), ( "stube", table, amber ), ( "verladeplatz", crane, amber ),
            ( "geraeteraum", device, blue ), ( "haus33", child, amber ), ( "muellhof", bins, ivory ),
            ( "kellerraum", jar, ivory ), ( "dorfplatz", well, blue ) ):
        sign( role, draw, k )


def kalvar_places():
    """Kalvar: the leader's map of the valley, the Concordance's leaflet, the crawler's stencil, the shift board's and
    the station's lettering."""
    s = Screen( 460, 176, 0, ( 62, 52, 36 ) )
    for r, c in ( ( 70, ( 120, 100, 66 ) ), ( 50, ( 144, 120, 78 ) ), ( 30, ( 168, 140, 90 ) ) ):
        s.ring( 150, 92, r, line=c, width=3 )
    s.line( [( 20, 150 ), ( 120, 110 ), ( 200, 120 ), ( 300, 60 ), ( 440, 50 )], ( 222, 214, 186 ), 5 )
    for x, y in ( ( 120, 110 ), ( 150, 92 ), ( 200, 120 ) ):
        s.ring( x, y, 8, fill=( 214, 70, 50 ) )
    s.d.rectangle( ( 640, 80, 760, 160 ), outline=( 222, 214, 186 ), width=8 )
    s.text( 350, 140, "T 7", ( 222, 214, 186 ), 40, True )
    s.save( "display_kalvar_karte", 5 )
    s = Screen( 232, 296, 0, ( 222, 216, 200 ) )
    s.box( 10, 10, 222, 62, fill=( 40, 74, 120 ) )
    s.text( 116, 36, "BÜRGER!", ( 236, 240, 248 ), 36, True )
    s.ring( 116, 120, 36, line=( 40, 74, 120 ), width=9 )
    s.line( [( 96, 120 ), ( 112, 138 ), ( 140, 100 )], ( 40, 74, 120 ), 9 )
    s.rows( 24, 176, 208, 276, 7, ( 80, 84, 96 ) )
    s.save( "display_kalvar_flugblatt", 4 )
    for name, text, col, w, h in ( ( "raeum", "RÄUMUNG 2", ( 236, 226, 190 ), 240, 80 ),
                                   ( "schicht", "NACHTSCHICHT 41", ( 250, 214, 140 ), 400, 80 ),
                                   ( "tiefe7", "TIEFE SIEBEN", ( 250, 214, 140 ), 424, 120 ) ):
        s = Screen( w, h, 0, ( 34, 28, 24 ) )
        s.box( 4, 4, w - 4, h - 4, line=col, width=3, r=8 )
        s.text( w / 2, h / 2, text, col, int( h * 0.45 ), True )
        s.save( "display_kalvar_" + name, 6 )


def kalvar_signs():
    def line( d, *pts, w=24 ):
        d.line( [c for q in pts for c in q], fill=255, width=w, joint="curve" )

    def box( d, *a, r=14, fill=255 ):
        d.rounded_rectangle( a, r, fill=fill )

    def ball( d, x, y, r, fill=255 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=fill )

    def ring( d, x, y, r, w=24 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=w )

    def map_( d ):
        ring( d, 256, 256, 150 )
        ring( d, 256, 256, 80 )
        ball( d, 256, 256, 26 )

    def cross( d ):
        box( d, 216, 110, 296, 400 )
        box( d, 112, 214, 400, 296 )

    def sack( d ):
        box( d, 130, 180, 382, 410, r=70 )
        box( d, 200, 110, 312, 190 )

    def gun( d ):
        ring( d, 190, 340, 70, 30 )
        line( d, ( 190, 300 ), ( 430, 170 ), w=60 )

    def mast( d ):
        line( d, ( 256, 420 ), ( 256, 100 ), w=30 )
        d.polygon( [( 256, 150 ), ( 390, 90 ), ( 390, 230 )], fill=255 )
        d.polygon( [( 256, 150 ), ( 122, 90 ), ( 122, 230 )], fill=255 )

    def grave( d ):
        d.pieslice( ( 120, 250, 392, 520 ), 180, 360, fill=255 )
        line( d, ( 256, 260 ), ( 256, 90 ), w=30 )
        ball( d, 256, 110, 46 )

    def crawler( d ):
        box( d, 90, 300, 420, 390, r=44 )
        box( d, 150, 200, 340, 300 )
        box( d, 420, 180, 450, 400 )

    def headframe( d ):
        line( d, ( 140, 420 ), ( 230, 130 ), ( 282, 130 ), ( 372, 420 ), w=28 )
        ring( d, 256, 120, 56, 20 )

    def lamps( d ):
        for y in ( 150, 260, 370 ):
            for x in ( 130, 214, 298, 382 ):
                ball( d, x, y, 30 )

    def charge( d ):
        for x in ( 150, 226, 302 ):
            box( d, x, 200, x + 60, 420 )
        line( d, ( 256, 200 ), ( 290, 110 ), ( 370, 100 ), w=18 )

    def station( d ):
        box( d, 90, 150, 422, 420 )
        for y in ( 190, 270 ):
            for x in ( 125, 225, 325 ):
                box( d, x, y, x + 60, y + 50, fill=0 )

    amber, blue, ivory = ( 246, 188, 90 ), ( 170, 200, 236 ), ( 234, 232, 220 )
    for role, draw, k in (
            ( "lagestand", map_, amber ), ( "stollenlazarett", cross, ivory ), ( "stollenlager", sack, ivory ),
            ( "bohrgeschuetz", gun, amber ), ( "flugblattplatz", mast, blue ), ( "graeberfeld", grave, ivory ),
            ( "raeumwrack", crawler, amber ), ( "foerderturm", headframe, amber ), ( "schichttafel", lamps, amber ),
            ( "ladungen", charge, ( 240, 120, 90 ) ), ( "tiefe_sieben", station, amber ) ):
        sign( role, draw, k )


def shift_places():
    """Ione's night shift: the duty plan, the label on the crates, the K series plate, chapter nine, the dose board's
    head, the radiation plate, the maintenance line's plate."""
    s = Screen( 400, 148, 0, ( 16, 22, 34 ) )
    s.text( 20, 10, "DIENSTPLAN DECK 3", AMBER, 24 )
    for i, ( who, what ) in enumerate( ( ( "SARRATH", "WARTUNG" ), ( "OYELARAN", "KRANK" ), ( "BRASK", "BEREITSCHAFT" ) ) ):
        s.text( 30, 48 + i * 28, who, PALE, 20 )
        s.text( 210, 48 + i * 28, what, ( 224, 110, 90 ) if i == 1 else PALE, 20 )
    s.text( 20, 132, "CHARGE 2281-2296 VOR SCHICHTBEGINN", ( 120, 190, 220 ), 12 )
    s.save( "display_shift_dienstplan", 4 )
    s = Screen( 320, 168, 0, ( 222, 214, 190 ) )
    s.text( 160, 30, "STEUEREINHEIT 2284", ( 30, 30, 34 ), 28, True )
    s.text( 160, 72, "KERNBANK VELM", ( 30, 30, 34 ), 24, True )
    s.text( 160, 108, "NICHT STÜRZEN", ( 172, 50, 40 ), 24, True )
    s.text( 160, 140, "NICHT ANSPRECHEN", ( 172, 50, 40 ), 24, True )
    s.save( "display_shift_etikett", 4 )
    for name, text, col, w, h in ( ( "kserie", "K-07", ( 250, 214, 140 ), 224, 68 ), ( "strahlung", "DOSIS", ( 170, 240, 190 ), 224, 80 ),
                                   ( "leitung", "LEITUNG 3", ( 150, 220, 250 ), 270, 90 ) ):
        s = Screen( w, h, 0, ( 20, 24, 32 ) )
        s.box( 4, 4, w - 4, h - 4, line=col, width=3, r=8 )
        s.text( w / 2, h / 2, text, col, int( h * 0.5 ), True )
        s.save( "display_shift_" + name, 6 )
    s = Screen( 420, 282, 0, ( 214, 210, 196 ) )
    s.text( 24, 16, "HANDBUCH  KAPITEL 9", ( 40, 44, 56 ), 30 )
    s.rows( 24, 70, 396, 150, 4, ( 110, 112, 120 ) )
    s.text( 210, 186, "NICHT ANTWORTEN.", ( 172, 46, 38 ), 34, True )
    s.text( 210, 230, "MELDEN UND ZURÜCKSETZEN.", ( 172, 46, 38 ), 22, True )
    s.save( "display_shift_kapitel", 3 )
    s = Screen( 360, 104, 0, ( 24, 40, 34 ) )
    s.text( 180, 52, "DOSIMETERKARTEN", ( 180, 236, 200 ), 34, True )
    s.save( "display_shift_dosis", 4 )


def shift_signs():
    def line( d, *pts, w=24 ):
        d.line( [c for q in pts for c in q], fill=255, width=w, joint="curve" )

    def box( d, *a, r=14, fill=255 ):
        d.rounded_rectangle( a, r, fill=fill )

    def ring( d, x, y, r, w=24 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=w )

    def ball( d, x, y, r, fill=255 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=fill )

    def screens( d ):
        for x in ( 90, 214, 338 ):
            box( d, x, 170, x + 90, 270 )
        box( d, 110, 320, 402, 360 )

    def crate( d ):
        box( d, 100, 190, 412, 400 )
        line( d, ( 100, 190 ), ( 160, 110 ), ( 470, 110 ), w=20 )

    def racks( d ):
        for x in ( 90, 216, 342 ):
            box( d, x, 100, x + 80, 420 )
            for y in ( 150, 230, 310 ):
                ball( d, x + 40, y, 14, 0 )

    def cradle( d ):
        line( d, ( 130, 420 ), ( 130, 140 ), ( 382, 140 ), ( 382, 420 ), w=30 )
        box( d, 190, 250, 322, 380 )

    def welder( d ):
        line( d, ( 100, 120 ), ( 412, 120 ), w=40 )
        line( d, ( 200, 130 ), ( 150, 250 ), ( 240, 350 ), w=26 )
        ball( d, 260, 380, 30 )

    def book( d ):
        box( d, 100, 130, 250, 390 )
        box( d, 262, 130, 412, 390 )

    def dose( d ):
        for a in ( 90, 210, 330 ):
            d.pieslice( ( 100, 100, 412, 412 ), a - 30, a + 30, fill=255 )
        ball( d, 256, 256, 52, 0 )
        ball( d, 256, 256, 30 )

    def bunk( d ):
        for y in ( 200, 330 ):
            box( d, 90, y, 422, y + 40 )
        for x in ( 90, 398 ):
            box( d, x, 130, x + 24, 420 )

    def phone( d ):
        line( d, ( 140, 160 ), ( 180, 130 ), ( 240, 210 ), ( 210, 240 ), ( 270, 310 ), ( 300, 280 ), ( 380, 340 ), ( 350, 380 ), w=34 )

    def relay( d ):
        ring( d, 256, 256, 150, 30 )
        ball( d, 256, 256, 70 )

    def core( d ):
        box( d, 140, 160, 372, 380, r=50 )
        ball( d, 256, 270, 44, 0 )

    blue, amber, red, ivory = ( 170, 200, 236 ), ( 246, 188, 90 ), ( 240, 120, 90 ), ( 234, 232, 220 )
    for role, draw, k in (
            ( "nachtpult", screens, blue ), ( "kistenlager", crate, ivory ), ( "kernracks", racks, blue ),
            ( "ladebuchten", cradle, amber ), ( "schweissbahn", welder, amber ), ( "handbuch", book, red ),
            ( "dosisbrett", dose, ( 150, 230, 170 ) ), ( "pausenecke", bunk, ivory ), ( "wartungsleitung", phone, blue ),
            ( "relaiszentrale", relay, red ), ( "ersatzkerne", core, red ) ):
        sign( role, draw, k )


def talgrund_places():
    """Talgrund: the welcome sign as the note has it, the pump's plate, the child's counter, the number on the
    container, the household form with its empty field, the record and the line written over."""
    ink, wood = ( 52, 40, 30 ), ( 214, 190, 148 )
    s = Screen( 624, 196, 0, wood )
    s.text( 312, 48, "TALGRUND", ( 140, 52, 40 ), 72, True )
    s.text( 312, 112, "412 Seelen, 3 Kühe, 1 Pumpe", ink, 36, True )
    s.text( 312, 162, "Wer die Pumpe repariert, isst umsonst.", ( 60, 100, 60 ), 26, True )
    s.save( "display_talgrund_schild", 3 )
    s = Screen( 224, 64, 0, wood )
    s.text( 112, 32, "PUMPE 1", ink, 34, True )
    s.save( "display_talgrund_pumpe", 3 )
    s = Screen( 360, 236, 0, ( 150, 70, 52 ) )
    chalk, yellow = ( 240, 236, 220 ), ( 250, 210, 60 )
    s.ring( 110, 96, 70, line=chalk, width=5 )
    s.ring( 110, 96, 30, fill=yellow )
    s.ring( 118, 92, 9, fill=ink )
    for x in ( 215, 250, 285, 320 ):
        for y in ( 40, 115 ):
            s.ring( x, y, 9, line=chalk, width=3 )
            s.line( [( x, y + 9 ), ( x, y + 36 )], chalk, 3 )
            s.line( [( x - 10, y + 48 ), ( x, y + 36 ), ( x + 10, y + 48 )], chalk, 3 )
            s.text( x, y - 20, str( ( x + y ) % 97 ), yellow, 16, True )
    s.text( 180, 205, "DER ZÄHLER", chalk, 38, True )
    s.save( "display_talgrund_zaehler", 4 )
    s = Screen( 320, 80, 0, ( 30, 36, 40 ) )
    s.text( 160, 40, "61 ERFASST", ( 236, 236, 224 ), 40, True )
    s.save( "display_talgrund_61", 4 )
    s = Screen( 490, 172, 0, ( 18, 28, 40 ) )
    s.text( 18, 10, "ERFASSUNGSBOGEN  HAUSHALT 77", AMBER, 24 )
    for i, ( k, v ) in enumerate( ( ( "Erwachsene", "2" ), ( "Kinder", "3" ), ( "Gesichert", "0" ) ) ):
        s.text( 30, 46 + i * 28, k, PALE, 20 )
        s.text( 260, 46 + i * 28, v, PALE, 20 )
    s.text( 30, 134, "Eignung zur Umsiedlung", PALE, 20 )
    s.box( 256, 128, 456, 160, line=( 232, 96, 70 ), width=3 )
    s.save( "display_talgrund_bogen", 3 )
    s = Screen( 132, 168, 0, ( 10, 18, 30 ) )
    s.rows( 10, 14, 122, 154, 11, PALE )
    s.save( "display_talgrund_protokoll", 6 )
    s = Screen( 132, 168, 0, ( 20, 12, 20 ) )
    s.text( 66, 24, "3.115", PALE, 30, True )
    s.text( 66, 66, "nicht bewertbar", ( 150, 150, 160 ), 14, True )
    s.line( [( 14, 66 ), ( 118, 66 )], ( 240, 70, 60 ), 4 )
    s.text( 66, 100, "JA", ( 240, 244, 255 ), 40, True )
    s.rows( 10, 126, 122, 158, 3, ( 130, 130, 150 ) )
    s.save( "display_talgrund_korrektur", 2 )


def talgrund_signs():
    def line( d, *pts, w=24 ):
        d.line( [c for q in pts for c in q], fill=255, width=w, joint="curve" )

    def box( d, *a, r=14, fill=255 ):
        d.rounded_rectangle( a, r, fill=fill )

    def ring( d, x, y, r, w=24 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), outline=255, width=w )

    def ball( d, x, y, r, fill=255 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=fill )

    def post( d ):
        box( d, 90, 150, 422, 270 )
        for x in ( 140, 346 ):
            box( d, x, 270, x + 30, 430 )

    def pump( d ):
        box( d, 190, 200, 300, 430 )
        line( d, ( 245, 210 ), ( 245, 120 ), ( 360, 120 ), ( 360, 200 ), w=34 )

    def cow( d ):
        box( d, 110, 220, 360, 340, r=50 )
        box( d, 330, 160, 420, 260, r=30 )
        for x in ( 140, 310 ):
            box( d, x, 330, x + 30, 420 )

    def cup( d ):
        box( d, 140, 220, 330, 380, r=50 )
        ring( d, 340, 290, 50, 24 )
        for x in ( 190, 260 ):
            line( d, ( x, 180 ), ( x + 20, 130 ), ( x, 90 ), w=18 )

    def barn( d ):
        d.polygon( [( 90, 230 ), ( 256, 90 ), ( 422, 230 )], fill=255 )
        box( d, 130, 230, 382, 420 )
        ball( d, 256, 320, 50, 0 )
        ball( d, 256, 320, 22 )

    def sack( d ):
        box( d, 130, 190, 382, 420, r=70 )
        box( d, 200, 120, 312, 200 )

    def form( d ):
        box( d, 130, 90, 382, 430 )
        for y in ( 150, 220, 290 ):
            box( d, 170, y, 342, y + 24, r=4, fill=0 )

    def crate( d ):
        box( d, 80, 180, 432, 380 )
        for x in ( 150, 226, 302, 378 ):
            line( d, ( x - 20, 190 ), ( x - 20, 370 ), w=10 )

    def lens( d ):
        ring( d, 220, 220, 120, 34 )
        line( d, ( 310, 310 ), ( 420, 420 ), w=50 )

    amber, blue, ivory = ( 246, 188, 90 ), ( 170, 200, 236 ), ( 234, 232, 220 )
    for role, draw, k in (
            ( "willkommen", post, amber ), ( "pumpenplatz", pump, ( 240, 130, 90 ) ), ( "kuhstall", cow, ivory ),
            ( "teetisch", cup, amber ), ( "scheune", barn, ( 240, 130, 90 ) ), ( "speicher", sack, ivory ),
            ( "erfassung", form, blue ), ( "container61", crate, blue ), ( "pruefung", lens, ivory ) ):
        sign( role, draw, k )


GLOW = { "display_plot": 1.5, "display_holo": 2.2, "display_nav": 1.7, "display_ship": 1.5, "display_scan": 1.6, "display_lots": 1.6, "display_dial": 1.1,
         "display_scratch": 0.22, "display_world": 1.0, "display_offer": 1.2, "display_offerno": 1.0,
         "display_survey": 1.0, "display_fortieth": 1.0, "display_penalty": 1.6,
         "display_origin_seren": 0.55, "display_origin_halden": 0.55, "display_origin_kael": 0.55, "display_ytug": 0.6,
         "display_ballon17": 0.5, "display_helium3": 0.6, "display_deuterium": 0.6, "display_tor16": 1.6, "display_grauweide": 0.8,
         "display_siegel12": 1.1, "display_liste12": 1.6,
         "display_flare3": 1.3, "display_list3": 0.3, "display_relay3": 1.4, "display_can3": 0.5, "display_berth3": 1.6,
         "display_dose11": 1.4, "display_portion11": 1.2, "display_coils11": 1.6, "display_spek11": 1.6,
         "display_cont22": 0.4, "display_class22": 0.4, "display_mass22": 1.4, "display_sort22": 1.6,
         "display_kinderbild4": 0.35, "display_tage42": 0.3, "display_netmilch": 0.5, "display_talgrund_schild": 0.3, "display_talgrund_pumpe": 0.3, "display_talgrund_zaehler": 0.3, "display_talgrund_61": 0.7, "display_talgrund_bogen": 0.8, "display_talgrund_protokoll": 0.9, "display_talgrund_korrektur": 1.0, "display_shift_dienstplan": 0.9, "display_shift_etikett": 0.3, "display_shift_kapitel": 0.45, "display_shift_kserie": 0.6, "display_shift_leitung": 0.8, "display_shift_strahlung": 0.7, "display_shift_dosis": 0.6, "display_kalvar_karte": 0.45, "display_kalvar_flugblatt": 0.5, "display_kalvar_raeum": 0.3, "display_kalvar_schicht": 0.6, "display_kalvar_tiefe7": 0.9, "display_kessel_boot": 0.35, "display_kessel_werbung": 1.1, "display_haus31": 0.6, "display_haus32": 0.25, "display_haus33": 0.7, "display_pegel4": 0.7, "display_taxi4": 1.2 }


def lines():
    """Their entries in decals.txt (no group: nothing scatters them; the pieces and the doors call them by name)."""
    out = []
    for name in sorted( n[:-4] for n in os.listdir( DECALS ) if n.endswith( ".png" ) and n.startswith( ( "display_", "sign_" ) ) ):
        w, h = Image.open( os.path.join( DECALS, name + ".png" ) ).size
        shines = name.startswith( "display_" )
        out.append( "decal %s floor 1.00 %.3f 1.60 %.2f %.1f a 0.60 0.60 0.60" %
                    ( name, h / w, 0.25 if shines else 0.7, GLOW.get( name, 1.4 ) if shines else 0.0 ) )
    return out


def night_places():
    """Halden's clearing order and the camp's count."""
    s = Screen( 520, 328, 0, ( 190, 184, 168 ) )
    ink = ( 40, 30, 44 )
    s.box( 6, 6, 514, 322, line=ink, width=4, r=6 )
    s.box( 22, 22, 498, 76, fill=( 168, 68, 40 ) )
    s.text( 260, 50, "14", ( 240, 232, 214 ), 50, True )
    for i in range( 7 ):
        y, x = 98 + i * 25, 30
        while x < 450 - ( i % 3 ) * 40:
            w = s.rng.randint( 18, 52 )
            s.box( x, y, x + w, y + 11, fill=ink )
            x += w + 9
    s.ring( 434, 272, 36, line=( 168, 68, 40 ), width=8 )
    s.line( [( 410, 296 ), ( 458, 248 )], ( 168, 68, 40 ), 6 )
    s.save( "display_hdboard" )

    s = Screen( 320, 224, 32, ( 8, 22, 26 ) )
    s.text( 160, 66, "214", CYAN, 90, True )
    for i in range( 3 ):
        s.box( 24, 130 + i * 28, 296, 146 + i * 28, line=DIM, width=2 )
        s.box( 24, 130 + i * 28, 24 + ( 200, 140, 252 )[i], 146 + i * 28, fill=( DIM, AMBER, CYAN )[i] )
    s.box( 3, 3, 316, 220, line=DIM, width=3, r=6 )
    s.save( "display_hdcount" )

    s = Screen( 480, 420, 0, ( 250, 232, 236 ) )   # the gardens' price list: what each death costs
    ink, rose = ( 60, 30, 56 ), ( 226, 88, 140 )
    s.box( 6, 6, 474, 414, line=rose, width=8, r=16 )
    s.text( 240, 44, "1  2  3 ...", rose, 40, True )
    for i in range( 6 ):
        y = 96 + i * 50
        x, k = 40, i % 6
        if k == 0:     # a fall
            s.line( [( x, y - 12 ), ( x + 18, y + 14 ), ( x + 30, y - 4 )], ink, 4 )
        elif k == 1:   # a blade
            s.ring( x + 16, y, 16, line=ink, width=4 )
            s.line( [( x + 16, y - 22 ), ( x + 16, y + 22 )], ink, 4 )
        elif k == 2:   # a worm
            s.line( [( x + j * 6, y + 8 * math.sin( j * 1.2 ) ) for j in range( 7 )], ink, 7 )
        elif k == 3:   # a shot
            s.ring( x + 16, y, 16, line=ink, width=4 )
            s.ring( x + 16, y, 6, fill=ink )
        elif k == 4:   # fire
            s.d.polygon( [( ( x + 16 ) * 2, ( y - 20 ) * 2 ), ( ( x + 32 ) * 2, ( y + 14 ) * 2 ), ( x * 2, ( y + 14 ) * 2 )], fill=ink )
        else:          # water
            for j in range( 3 ):
                s.line( [( x + t * 5, y - 10 + j * 11 + 4 * math.sin( t ) ) for t in range( 8 )], ink, 3 )
        for j in range( 5 ):
            s.ring( 130 + j * 20, y, 2, fill=rose )
        s.text( 260, y - 18, "%d,-" % ( ( 3, 5, 9, 2, 4, 1 )[i] * 10 ), ink, 36 )
        if i == 2:
            s.ring( 410, y, 20, fill=rose )
            s.text( 410, y, "!", ( 250, 232, 236 ), 28, True )
    s.save( "display_sgprices" )

    s = Screen( 320, 244, 32, ( 6, 22, 30 ) )   # the printer: a body from below up, the time left
    for i in range( 14 ):
        k = CYAN if i > 5 else DIM
        s.box( 60 - ( 16 if 5 < i < 9 else 0 ), 24 + i * 14, 110 + ( 16 if 5 < i < 9 else 0 ), 34 + i * 14, fill=k if i > 3 else GRID )
    s.text( 214, 60, "52'", PALE, 56, True )
    s.bars( 150, 120, 296, 210, 9, CYAN )
    s.box( 3, 3, 316, 240, line=DIM, width=3, r=6 )
    s.save( "display_sgprinter" )

    s = Screen( 720, 170, 0, ( 40, 26, 46 ) )   # the name over the park's gate
    s.text( 360, 84, "STERBEGÄRTEN", ( 255, 236, 190 ), 82, True )
    for i in range( 24 ):
        k = ( ( 226, 88, 140 ), ( 240, 196, 72 ), ( 108, 180, 206 ) )[i % 3]
        s.ring( 24 + i * 29, 16, 7, fill=k )
        s.ring( 24 + i * 29, 154, 7, fill=k )
    s.save( "display_sgtitle" )

    s = Screen( 448, 300, 32, ( 6, 20, 26 ) )   # the cutting head: how far into the sector, the mine in its way
    s.box( 20, 20, 428, 200, line=DIM, width=2 )
    for i in range( 5 ):
        s.box( 30 + i * 62, 30, 82 + i * 62, 190, fill=( 96, 62, 16 ) if i < 3 else None, line=AMBER, width=2 )
    s.ring( 350, 150, 24, line=RED, width=5 )
    s.text( 350, 150, "3", RED, 26, True )
    s.text( 24, 228, "4,2 s", RED, 44 )
    s.bars( 220, 220, 424, 284, 12, CYAN, RED )
    s.box( 3, 3, 444, 296, line=DIM, width=3, r=6 )
    s.save( "display_bncut" )

    s = Screen( 512, 320, 0, ( 208, 202, 186 ) )   # the cutting plan: sector nine, the old mine on the line
    ink = ( 44, 40, 40 )
    for i in range( 1, 7 ):
        s.line( [( i * 73, 16 ), ( i * 73, 304 )], ( 150, 144, 132 ), 1.5 )
    for i in range( 1, 4 ):
        s.line( [( 16, i * 80 ), ( 496, i * 80 )], ( 150, 144, 132 ), 1.5 )
    for x, y, r in ( ( 90, 90, 40 ), ( 180, 210, 56 ), ( 400, 70, 34 ) ):
        s.ring( x, y, r, line=ink, width=3 )
    s.line( [( 20, 270 ), ( 150, 190 ), ( 300, 165 ), ( 496, 60 )], ( 200, 40, 24 ), 7 )
    s.box( 268, 128, 340, 196, line=ink, width=5 )
    s.text( 304, 162, "3", ink, 44, True )
    s.text( 24, 20, "S-9", ( 200, 40, 24 ), 40 )
    s.box( 4, 4, 508, 316, line=ink, width=4, r=4 )
    s.save( "display_bnplan" )

    s = Screen( 320, 204, 0, ( 24, 20, 10 ) )   # the salvage crew's weight tally: a section, twenty tonnes, its price
    s.text( 160, 56, "20,0 t", AMBER, 68, True )
    s.text( 24, 104, "41", PALE, 40 )
    s.text( 188, 104, "140", PALE, 40 )
    for i in range( 14 ):
        s.box( 24 + i * 20, 162, 38 + i * 20, 184, fill=AMBER if i < 9 else None, line=AMBER, width=1.5 )
    s.box( 3, 3, 316, 200, line=( 120, 92, 44 ), width=3, r=6 )
    s.save( "display_tsweight" )


def first_places():
    """The two first places. The lighter: who has had their water today, the twelve ships of the chain before the red
    dwarf, forty-two strokes on a bulkhead. The Cooling Guts: the collection list, one line of it still warm."""
    s = Screen( 384, 304, 0 )
    for i in range( 9 ):
        for j in range( 7 ):
            x, y, had = 22 + i * 39, 74 + j * 32, ( i * 5 + j * 3 ) % 7 < 4
            s.box( x, y, x + 26, y + 22, fill=CYAN if had else None, line=CYAN if had else DIM, width=2, r=4 )
    s.text( 24, 14, "2,0", AMBER, 44 )
    s.text( 116, 30, "/ 3,0", DIM, 26 )
    s.box( 226, 22, 366, 48, line=RED, width=3, r=4 )
    s.box( 230, 26, 254, 44, fill=RED )
    s.save( "display_rationen" )

    s = Screen( 656, 232, 0 )
    for r, k in ( ( 128, ( 60, 14, 10 ) ), ( 104, ( 120, 26, 14 ) ), ( 84, ( 200, 58, 30 ) ) ):
        s.ring( 640, 210, r, fill=k )
    pts = [( 34 + i * 43, 44 + 118 * ( i / 11 ) ** 1.7 ) for i in range( 12 )]
    s.line( pts, DIM, 2 )
    for i, ( x, y ) in enumerate( pts ):
        k = AMBER if i == 7 else PALE
        s.line( [( x + 5, y + 2 ), ( x + 21, y + 7 )], ( 255, 190, 110 ), 4 )
        s.ring( x, y, 7 if i == 7 else 5, fill=k )
        s.rows( x - 14, y - 30, x + 18, y - 14, 2, k if i == 7 else CYAN )
    s.ring( pts[7][0], pts[7][1], 17, line=AMBER, width=3 )
    s.save( "display_kette" )

    s = Screen( 640, 128, 0, ( 74, 80, 84 ) )
    for i in range( 42 ):
        g, j = divmod( i, 5 )
        x, y = 26 + ( g % 9 ) * 68, 30
        if j < 4:
            s.line( [( x + j * 11, y + s.rng.randint( -4, 4 ) ), ( x + j * 11 + s.rng.randint( -3, 3 ), y + 64 )], ( 224, 222, 210 ), 4 )
        else:
            s.line( [( x - 8, y + 50 ), ( x + 44, y + 12 )], ( 224, 222, 210 ), 4 )
    s.save( "display_tage42", 4 )

    s = Screen( 448, 288, 0 )
    s.box( 14, 12, 434, 46, fill=( 14, 60, 74 ), r=4 )
    s.rows( 26, 20, 250, 44, 1, PALE )
    for i in range( 6 ):
        y, warm = 60 + i * 37, i == 5
        k = RED if warm else CYAN
        s.ring( 34, y + 12, 9, fill=k )
        s.box( 24, y + 22, 44, y + 30, fill=k, r=4 )
        s.rows( 60, y + 4, 290, y + 26, 2, k )
        if warm:
            s.bars( 306, y, 360, y + 28, 6, RED )
        else:
            s.line( [( 306, y + 16 ), ( 360, y + 16 )], DIM, 3 )
        s.box( 392, y, 418, y + 26, line=k, width=3, r=3 )
        if not warm:
            s.line( [( 397, y + 13 ), ( 404, y + 21 ), ( 415, y + 5 )], GREEN, 4 )
    s.save( "display_abholung" )


def first_signs():
    def bar( d, *p, w=26, k=255 ):
        d.line( p, fill=k, width=w, joint="curve" )

    def disc( d, x, y, r, k=255 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=k )

    def ladder( d ):
        for x in ( 180, 332 ):
            bar( d, ( x, 90 ), ( x, 420 ) )
        for y in range( 130, 420, 62 ):
            bar( d, ( 180, y ), ( 332, y ), w=20 )

    def spoon( d ):
        d.arc( ( 110, 150, 402, 420 ), 0, 180, fill=255, width=30 )
        bar( d, ( 100, 285 ), ( 412, 285 ) )
        for x in ( 190, 256, 322 ):
            bar( d, ( x, 240 ), ( x + 14, 180 ), ( x, 120 ), w=16 )

    def can( d ):
        d.rounded_rectangle( ( 140, 190, 340, 420 ), 24, fill=255 )
        bar( d, ( 180, 180 ), ( 180, 130 ), ( 290, 130 ), ( 290, 180 ) )
        d.polygon( [( 400, 110 ), ( 436, 190 ), ( 364, 190 )], fill=255 )
        disc( d, 400, 200, 37 )

    def bay( d ):
        d.rectangle( ( 100, 110, 412, 410 ), outline=255, width=26 )
        d.rectangle( ( 180, 250, 332, 384 ), fill=255 )
        d.polygon( [( 256, 130 ), ( 316, 200 ), ( 196, 200 )], fill=255 )

    def dome( d ):
        d.pieslice( ( 90, 110, 422, 442 ), 180, 360, fill=255 )
        bar( d, ( 80, 310 ), ( 432, 310 ) )
        for x in ( 190, 256, 322 ):
            disc( d, x, 226, 15, 0 )
        disc( d, 256, 380, 30 )

    def homes( d ):
        for y in ( 110, 270 ):
            d.rectangle( ( 90, y, 422, y + 130 ), outline=255, width=22 )
            d.rectangle( ( 226, y + 20, 286, y + 118 ), fill=255 )
            for x in ( 150, 362 ):
                bar( d, ( x, y + 18 ), ( x, y + 114 ), w=14 )

    def hatch( d ):
        d.ellipse( ( 96, 96, 416, 416 ), outline=255, width=30 )
        for y in ( 190, 256, 322 ):
            bar( d, ( 190, y ), ( 322, y ), w=24 )

    def pump( d ):
        disc( d, 230, 290, 120 )
        disc( d, 230, 290, 52, 0 )
        bar( d, ( 230, 180 ), ( 420, 180 ), w=50 )
        bar( d, ( 100, 420 ), ( 370, 420 ) )

    def drip( d ):
        bar( d, ( 90, 120 ), ( 256, 200 ), ( 422, 120 ), w=30 )
        for x, y in ( ( 256, 280 ), ( 200, 350 ), ( 312, 350 ) ):
            d.polygon( [( x, y - 46 ), ( x + 24, y + 6 ), ( x - 24, y + 6 )], fill=255 )
            disc( d, x, y + 12, 25 )
        bar( d, ( 110, 420 ), ( 402, 420 ) )

    def fins( d ):
        for i in range( 6 ):
            bar( d, ( 126 + i * 52, 130 ), ( 126 + i * 52, 382 ), w=24 )
        bar( d, ( 80, 256 ), ( 432, 256 ), w=40 )

    def valve( d ):
        d.ellipse( ( 106, 106, 406, 406 ), outline=255, width=34 )
        for a in range( 3 ):
            c, q = 150 * math.cos( a * math.pi / 3 ), 150 * math.sin( a * math.pi / 3 )
            bar( d, ( 256 - c, 256 - q ), ( 256 + c, 256 + q ), w=24 )

    def shaft( d ):
        for x in ( 120, 392 ):
            bar( d, ( x, 90 ), ( x, 420 ), w=34 )
        bar( d, ( 256, 100 ), ( 256, 330 ), w=34 )
        d.polygon( [( 256, 420 ), ( 326, 310 ), ( 186, 310 )], fill=255 )

    def flake( d ):
        for a in range( 3 ):
            c, q = math.cos( a * math.pi / 3 + math.pi / 6 ), math.sin( a * math.pi / 3 + math.pi / 6 )
            bar( d, ( 256 - 160 * c, 256 - 160 * q ), ( 256 + 160 * c, 256 + 160 * q ) )
            for s in ( -1, 1 ):
                x, y = 256 + s * 110 * c, 256 + s * 110 * q
                for t in ( 0.7, -0.7 ):
                    u = math.atan2( s * q, s * c ) + t
                    bar( d, ( x, y ), ( x + 52 * math.cos( u ), y + 52 * math.sin( u ) ), w=18 )

    def ramp( d ):
        d.polygon( [( 90, 400 ), ( 422, 400 ), ( 422, 230 )], fill=255 )
        d.rounded_rectangle( ( 120, 130, 300, 210 ), 40, fill=255 )
        disc( d, 340, 170, 34 )

    def heap( d ):
        d.polygon( [( 90, 410 ), ( 180, 270 ), ( 256, 320 ), ( 320, 240 ), ( 422, 410 )], fill=255 )
        bar( d, ( 256, 80 ), ( 256, 150 ) )
        bar( d, ( 180, 230 ), ( 200, 160 ), ( 312, 160 ), ( 332, 230 ) )

    def press( d ):
        d.rectangle( ( 100, 90, 412, 150 ), fill=255 )
        d.rectangle( ( 200, 150, 312, 260 ), fill=255 )
        d.rectangle( ( 130, 360, 382, 410 ), fill=255 )
        d.polygon( [( 256, 340 ), ( 306, 280 ), ( 206, 280 )], fill=255 )

    cream, blue, amber, cold = ( 236, 226, 200 ), ( 150, 198, 226 ), ( 240, 180, 90 ), ( 176, 226, 236 )
    for role, draw, k in ( ( "mannschaftsgang", ladder, cream ), ( "fluechtlingsmesse", spoon, amber ), ( "wasserausgabe", can, blue ),
                           ( "enterschleuse", bay, amber ), ( "aussichtskuppel", dome, blue ), ( "wohnfracht", homes, cream ),
                           ( "ilkasnische", homes, amber ), ( "wartungszugang", hatch, amber ), ( "pumpenraum_k7", pump, cold ),
                           ( "kondensatfang", drip, cold ), ( "waermetauscher", fins, amber ), ( "ventilstation", valve, amber ),
                           ( "kuehlschacht", shaft, cold ), ( "kuehllager", flake, cold ), ( "abholrampe", ramp, cream ),
                           ( "schrottbunker", heap, amber ), ( "drohnenwerk", press, amber ) ):
        sign( role, draw, k )


def glyphs():
    """Figures shared by the signs of the places between the missions: name -> what draws it."""
    def bar( d, *p, w=26, k=255 ):
        d.line( p, fill=k, width=w, joint="curve" )

    def disc( d, x, y, r, k=255 ):
        d.ellipse( ( x - r, y - r, x + r, y + r ), fill=k )

    def glass( d ):
        d.polygon( [( 150, 120 ), ( 330, 120 ), ( 306, 400 ), ( 174, 400 )], fill=255 )
        d.arc( ( 290, 170, 410, 320 ), 270, 90, fill=255, width=28 )
        d.polygon( [( 178, 150 ), ( 302, 150 ), ( 298, 200 ), ( 182, 200 )], fill=0 )

    def table( d ):
        d.ellipse( ( 150, 170, 362, 270 ), fill=255 )
        bar( d, ( 256, 250 ), ( 256, 390 ) )
        d.arc( ( 80, 130, 432, 420 ), 150, 210, fill=255, width=30 )
        d.arc( ( 80, 130, 432, 420 ), 330, 30, fill=255, width=30 )

    def keg( d ):
        d.rounded_rectangle( ( 150, 100, 362, 412 ), 60, fill=255 )
        for y in ( 180, 320 ):
            d.rectangle( ( 140, y, 372, y + 22 ), fill=0 )

    def flame( d ):
        d.polygon( [( 256, 80 ), ( 350, 250 ), ( 330, 370 ), ( 256, 420 ), ( 182, 370 ), ( 162, 250 ), ( 214, 210 )], fill=255 )
        d.polygon( [( 256, 260 ), ( 296, 340 ), ( 256, 390 ), ( 216, 340 )], fill=0 )

    def lift( d ):
        d.rectangle( ( 130, 90, 382, 420 ), outline=255, width=26 )
        d.polygon( [( 256, 130 ), ( 326, 230 ), ( 186, 230 )], fill=255 )
        d.polygon( [( 256, 380 ), ( 326, 280 ), ( 186, 280 )], fill=255 )

    def bed( d ):
        bar( d, ( 90, 160 ), ( 90, 390 ) )
        bar( d, ( 90, 320 ), ( 422, 320 ), ( 422, 390 ) )
        disc( d, 156, 254, 38 )
        d.rounded_rectangle( ( 206, 220, 422, 300 ), 30, fill=255 )

    def cross( d ):
        d.rectangle( ( 206, 96, 306, 416 ), fill=255 )
        d.rectangle( ( 96, 206, 416, 306 ), fill=255 )

    def wrench( d ):
        bar( d, ( 170, 350 ), ( 330, 190 ), w=54 )
        disc( d, 350, 170, 76 )
        d.polygon( [( 350, 170 ), ( 440, 80 ), ( 440, 170 )], fill=0 )
        disc( d, 158, 362, 46 )

    def star( d ):
        for r in ( 150, 96 ):
            d.ellipse( ( 256 - r, 256 - r, 256 + r, 256 + r ), outline=255, width=16 )
        disc( d, 256, 256, 44 )
        disc( d, 256 + 106, 256 - 106, 28 )
        disc( d, 256 - 96, 256, 20 )

    def probe( d ):
        d.arc( ( 130, 40, 382, 240 ), 20, 160, fill=255, width=30 )
        bar( d, ( 256, 220 ), ( 256, 130 ), w=14 )
        d.rectangle( ( 186, 240, 326, 360 ), fill=255 )
        for x in ( 150, 362 ):
            bar( d, ( ( x + 256 ) // 2, 350 ), ( x, 430 ), w=18 )

    def radio( d ):
        disc( d, 256, 300, 34 )
        bar( d, ( 256, 300 ), ( 256, 430 ) )
        for r in ( 90, 150 ):
            d.arc( ( 256 - r, 300 - r, 256 + r, 300 + r ), 205, 335, fill=255, width=24 )

    def bowl( d ):
        d.arc( ( 110, 150, 402, 420 ), 0, 180, fill=255, width=34 )
        bar( d, ( 100, 285 ), ( 412, 285 ) )
        for x in ( 200, 256, 312 ):
            bar( d, ( x, 240 ), ( x + 14, 180 ), ( x, 120 ), w=16 )

    def crate( d ):
        d.rectangle( ( 106, 146, 406, 406 ), outline=255, width=28 )
        bar( d, ( 106, 146 ), ( 406, 406 ), w=24 )
        bar( d, ( 406, 146 ), ( 106, 406 ), w=24 )

    def leaf( d ):
        d.pieslice( ( 130, 90, 480, 440 ), 180, 270, fill=255 )
        d.pieslice( ( -44, -84, 306, 266 ), 0, 90, fill=255 )
        bar( d, ( 150, 440 ), ( 256, 200 ), w=20, k=255 )

    def mirror( d ):
        d.rounded_rectangle( ( 160, 80, 352, 430 ), 90, outline=255, width=26 )
        bar( d, ( 210, 250 ), ( 290, 160 ), w=16 )
        bar( d, ( 220, 320 ), ( 310, 220 ), w=16 )

    def house( d ):
        d.polygon( [( 256, 90 ), ( 430, 240 ), ( 82, 240 )], fill=255 )
        d.rectangle( ( 130, 240, 382, 410 ), fill=255 )
        d.rectangle( ( 222, 300, 290, 410 ), fill=0 )

    def parcel( d ):
        d.rounded_rectangle( ( 106, 156, 406, 396 ), 20, fill=255 )
        d.rectangle( ( 240, 156, 272, 396 ), fill=0 )
        d.rectangle( ( 106, 230, 406, 256 ), fill=0 )
        d.arc( ( 180, 90, 256, 170 ), 90, 360, fill=255, width=20 )
        d.arc( ( 256, 90, 332, 170 ), 180, 90, fill=255, width=20 )

    def tram( d ):
        d.rounded_rectangle( ( 130, 110, 382, 370 ), 50, fill=255 )
        d.rectangle( ( 166, 160, 346, 260 ), fill=0 )
        for x in ( 190, 322 ):
            disc( d, x, 315, 20, 0 )
        bar( d, ( 100, 420 ), ( 412, 420 ), w=20 )

    def people( d ):
        for x, y, r in ( ( 170, 190, 44 ), ( 342, 190, 44 ), ( 256, 150, 52 ) ):
            disc( d, x, y, r )
            d.pieslice( ( x - r * 1.7, y + r * 1.2, x + r * 1.7, y + r * 5.2 ), 180, 360, fill=255 )

    def scroll( d ):
        d.rectangle( ( 140, 90, 372, 420 ), fill=255 )
        for y in range( 140, 380, 48 ):
            d.rectangle( ( 176, y, 336 - ( y // 48 % 3 ) * 30, y + 18 ), fill=0 )

    def scales( d ):
        bar( d, ( 256, 90 ), ( 256, 400 ) )
        bar( d, ( 110, 160 ), ( 402, 160 ), w=22 )
        for x in ( 130, 382 ):
            d.pieslice( ( x - 72, 220, x + 72, 364 ), 0, 180, fill=255 )
            bar( d, ( x, 160 ), ( x - 60, 290 ), w=8 )
            bar( d, ( x, 160 ), ( x + 60, 290 ), w=8 )
        bar( d, ( 170, 410 ), ( 342, 410 ) )

    def clamp( d ):
        d.arc( ( 90, 90, 422, 422 ), 130, 50, fill=255, width=46 )
        for x in ( 150, 362 ):
            d.rectangle( ( x - 40, 350, x + 40, 400 ), fill=255 )

    def tower( d ):
        d.polygon( [( 206, 420 ), ( 306, 420 ), ( 284, 190 ), ( 228, 190 )], fill=255 )
        d.rounded_rectangle( ( 150, 110, 362, 190 ), 24, fill=255 )
        bar( d, ( 256, 110 ), ( 256, 70 ), w=12 )

    def rack( d ):
        for y in ( 110, 210, 310 ):
            d.rectangle( ( 130, y, 382, y + 76 ), fill=255 )
            for x in ( 170, 216 ):
                disc( d, x, y + 38, 14, 0 )

    def suit( d ):
        disc( d, 256, 190, 100 )
        d.rounded_rectangle( ( 186, 150, 326, 230 ), 36, fill=0 )
        d.pieslice( ( 116, 290, 396, 560 ), 180, 360, fill=255 )

    def fire( d ):
        d.rounded_rectangle( ( 176, 170, 306, 420 ), 40, fill=255 )
        d.rectangle( ( 216, 120, 266, 170 ), fill=255 )
        bar( d, ( 266, 140 ), ( 380, 110 ), w=20 )
        bar( d, ( 380, 90 ), ( 380, 180 ), w=12 )

    return dict( ( n, f ) for n, f in locals().items() if callable( f ) and n not in ( "bar", "disc" ) )


def hub_signs():
    """What the rooms of the places between the missions are for."""
    draw = glyphs()
    cream, blue, amber, cold, green = ( 236, 226, 200 ), ( 150, 198, 226 ), ( 240, 180, 90 ), ( 176, 226, 236 ), ( 160, 210, 150 )
    for role, glyph, k in HUB_ROOMS:
        sign( role, draw[glyph], locals()[k] )


HUB_ROOMS = (
    ( "trinkhalle", "glass", "amber" ),
    ( "stammnische", "table", "amber" ),
    ( "fasslager", "keg", "cold" ),
    ( "waermeplatz", "flame", "amber" ),
    ( "trommelgasse", "people", "cream" ),
    ( "achsaufzug", "lift", "amber" ),
    ( "armenklinik", "cross", "blue" ),
    ( "unterkunft", "bed", "cream" ),
    ( "werkstatt_anand", "wrench", "amber" ),
    ( "sternbruecke", "star", "blue" ),
    ( "sondenkammer", "probe", "cold" ),
    ( "funkraum", "radio", "amber" ),
    ( "kiris_werkstatt", "wrench", "amber" ),
    ( "schiffsmesse", "bowl", "amber" ),
    ( "sondenraum", "crate", "cream" ),
    ( "aufwachzimmer", "bed", "blue" ),
    ( "einstellung", "mirror", "blue" ),
    ( "klinikterrasse", "leaf", "green" ),
    ( "ringwohnung", "house", "cream" ),
    ( "ringschlafzimmer", "bed", "cream" ),
    ( "ringgarten", "leaf", "green" ),
    ( "ausgabestelle", "parcel", "amber" ),
    ( "kiris_laube", "wrench", "amber" ),
    ( "ringbahnhof", "tram", "blue" ),
    ( "ringpromenade", "people", "cream" ),
)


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
    inner_places()
    signs()
    more_signs()
    hall_signs()
    inner_signs()
    open_places()
    open_signs()
    night_places()
    skin_places()
    skin_signs()
    kael_places()
    kael_signs()
    stream_places()
    stream_signs()
    drowned_places()
    drowned_signs()
    net_places()
    net_signs()
    kessel_places()
    kessel_signs()
    kalvar_places()
    kalvar_signs()
    shift_places()
    shift_signs()
    talgrund_places()
    talgrund_signs()
    first_places()
    first_signs()
    hub_signs()
    path = os.path.join( DECALS, "decals.txt" )
    with open( path, encoding="utf-8" ) as f:
        old = [l for l in f.read().splitlines() if not l.startswith( ( "decal display_", "decal sign_" ) )]
    with open( path, "w", encoding="utf-8", newline="\n" ) as f:
        f.write( "\n".join( old + lines() ) + "\n" )
    print( len( lines() ), "screens and signs" )


if __name__ == "__main__":
    main()
