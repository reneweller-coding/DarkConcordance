/**
 * @file FigureKinds.cpp
 * @brief The gear kit: merged rigid pieces, skinned drapes.
 * @author Rene Weller
 */
#include "FigureKinds.h"
#include "Ledger.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>

namespace spaceopera
{

namespace
{

// The standing figure's joints (Figure.cpp): the heights the drapes are weighted by.
constexpr float Hips = 0.967f;
constexpr float Knee = Hips - 0.04f - 0.42f;

/** @brief Smoothstep of x clamped to 0..1. */
float smooth( float x )
{
    x = Clamp( x, 0.0f, 1.0f );
    return x * x * ( 3.0f - 2.0f * x );
}

/** @brief The bones a point of a drape at (x, y) hangs on, and how much. */
void weigh( float x, float y, unsigned char ids[4], float weights[4] )
{
    float w[(int)DrapeBoneE::COUNT] = {};
    // Above the waist it goes with the chest, at the waist over to the hips.
    const float chest = smooth( ( y - ( Hips + 0.06f ) ) / 0.22f );
    // Below the hips the thighs take it (each its own side, between them both), below the knees the shins.
    const float leg = 0.92f * smooth( ( Hips + 0.08f - y ) / 0.3f ) * ( 1.0f - chest );
    const float low = 0.65f * smooth( ( Knee + 0.04f - y ) / 0.18f );
    const float left = smooth( 0.5f + x / 0.18f );
    w[(int)DrapeBoneE::SPINE] = chest;
    w[(int)DrapeBoneE::PELVIS] = 1.0f - chest - leg;
    w[(int)DrapeBoneE::THIGH_L] = leg * left * ( 1.0f - low );
    w[(int)DrapeBoneE::THIGH_R] = leg * ( 1.0f - left ) * ( 1.0f - low );
    w[(int)DrapeBoneE::SHIN_L] = leg * left * low;
    w[(int)DrapeBoneE::SHIN_R] = leg * ( 1.0f - left ) * low;
    // The four heaviest.
    float sum = 0.0f;
    for ( int k = 0; k < 4; ++k )
    {
        int best = 0;
        for ( int b = 1; b < (int)DrapeBoneE::COUNT; ++b )
            if ( w[b] > w[best] ) best = b;
        ids[k] = (unsigned char)best;
        weights[k] = w[best];
        sum += w[best];
        w[best] = -1.0f;
    }
    for ( int k = 0; k < 4; ++k ) weights[k] = fmaxf( weights[k], 0.0f ) / sum;
}

}   // namespace

MeshBuilder &GearKit::on( BoneE bone, GearE what, Color colour, Vector4 glow )
{
    if ( what != GearE::CLOTH ) colour = WHITE;
    // The dark parts (straps' buckles, grips, soles) are drawn as near-black cloth: one draw less on most bones.
    if ( what == GearE::DARK ) what = GearE::CLOTH, colour = { 44, 44, 48, 255 };
    if ( m_thin && what == GearE::BRASS ) what = GearE::CLOTH, colour = { 196, 154, 72, 255 };
    // One mesh, one draw, for all of a bone's pieces of one stuff: their colours go into the vertices (in linear light,
    // as the shader multiplies them onto a white tint).
    const Key key = { (int)bone, (int)what, (int)( glow.x * 100.0f ), (int)( glow.y * 100.0f ),
                      (int)( glow.z * 100.0f ) };
    auto      known = m_batches.find( key );
    if ( known == m_batches.end() ) known = m_batches.emplace( key, Batch{ bone, what, glow, {} } ).first;
    auto linear = []( unsigned char c ) { return (unsigned char)( 255.0f * powf( c / 255.0f, 2.2f ) + 0.5f ); };
    known->second.m_shapes.m_color = { linear( colour.r ), linear( colour.g ), linear( colour.b ), 255 };
    return known->second.m_shapes;
}

void GearKit::box( BoneE bone, GearE what, Color colour, Vector3 at, Vector3 half, float radius, Vector3 turn )
{
    const float r = fminf( radius, 0.95f * fminf( half.x, fminf( half.y, half.z ) ) );
    on( bone, what, colour ).roundedBox( place( at, turn ), half, r, r > 0.04f ? 3 : 2 );
}

void GearKit::lamp( BoneE bone, Vector4 glow, Vector3 at, Vector3 half, Vector3 turn )
{
    on( bone, GearE::GLOW, WHITE, glow )
        .roundedBox( place( at, turn ), half, 0.8f * fminf( half.x, fminf( half.y, half.z ) ), 2 );
}

void GearKit::tube( BoneE bone, GearE what, Color colour, const std::vector<Vector3> &path, float radius, int sides )
{
    on( bone, what, colour ).tube( path, std::vector<float>( path.size(), radius ), sides );
}

void GearKit::turned( BoneE bone, GearE what, Color colour, Vector3 at, Vector3 turn,
                      const std::vector<Vector2> &profile, int sides, Vector2 stretch )
{
    Matrix m = MatrixMultiply( MatrixScale( stretch.x, 1.0f, stretch.y ), place( at, turn ) );
    on( bone, what, colour ).lathe( m, profile, sides );
}

void GearKit::drape( Color colour, const std::vector<Ring> &rings, float from, float to, float ragged )
{
    // Cut finer between the rings given, so that it bends smoothly.
    std::vector<Ring> cut;
    for ( size_t i = 0; i + 1 < rings.size(); ++i )
    {
        const Ring &a = rings[i], &b = rings[i + 1];
        const int   n = std::max( 1, (int)ceilf( fabsf( a.m_y - b.m_y ) / 0.09f ) );
        for ( int k = 0; k < n; ++k )
        {
            const float t = (float)k / n;
            cut.push_back( { Lerp( a.m_y, b.m_y, t ), Lerp( a.m_x, b.m_x, t ), Lerp( a.m_z, b.m_z, t ),
                             Lerp( a.m_back, b.m_back, t ) } );
        }
    }
    cut.push_back( rings.back() );
    const int rows = (int)cut.size();
    const int cols = std::max( 6, (int)ceilf( ( to - from ) / 0.26f ) ) + 1;
    Mesh      m = {};
    m.vertexCount = rows * cols;
    m.triangleCount = ( rows - 1 ) * ( cols - 1 ) * 2;
    m.vertices = (float *)MemAlloc( m.vertexCount * 3 * sizeof( float ) );
    m.normals = (float *)MemAlloc( m.vertexCount * 3 * sizeof( float ) );
    m.texcoords = (float *)MemAlloc( m.vertexCount * 2 * sizeof( float ) );
    m.colors = (unsigned char *)MemAlloc( m.vertexCount * 4 );
    m.boneIds = (unsigned char *)MemAlloc( m.vertexCount * 4 );
    m.boneWeights = (float *)MemAlloc( m.vertexCount * 4 * sizeof( float ) );
    m.indices = (unsigned short *)MemAlloc( m.triangleCount * 3 * sizeof( unsigned short ) );
    std::vector<Vector3> pos( m.vertexCount );
    for ( int r = 0; r < rows; ++r )
        for ( int c = 0; c < cols; ++c )
        {
            const float a = from + ( to - from ) * c / ( cols - 1 );
            float       y = cut[r].m_y;
            if ( r == rows - 1 ) y += ( c % 2 ? ragged : 0.0f ) + ( c % 3 == 0 ? ragged * 0.6f : 0.0f );
            pos[r * cols + c] = { cut[r].m_x * sinf( a ), y, cut[r].m_z * cosf( a ) - cut[r].m_back };
        }
    for ( int r = 0; r < rows; ++r )
        for ( int c = 0; c < cols; ++c )
        {
            const int     i = r * cols + c;
            const Vector3 du =
                Vector3Subtract( pos[r * cols + std::min( c + 1, cols - 1 )], pos[r * cols + std::max( c - 1, 0 )] );
            const Vector3 dv =
                Vector3Subtract( pos[std::min( r + 1, rows - 1 ) * cols + c], pos[std::max( r - 1, 0 ) * cols + c] );
            const Vector3 n = Vector3Normalize( Vector3CrossProduct( dv, du ) );
            m.vertices[i * 3] = pos[i].x, m.vertices[i * 3 + 1] = pos[i].y, m.vertices[i * 3 + 2] = pos[i].z;
            m.normals[i * 3] = n.x, m.normals[i * 3 + 1] = n.y, m.normals[i * 3 + 2] = n.z;
            m.texcoords[i * 2] = (float)c / ( cols - 1 ), m.texcoords[i * 2 + 1] = (float)r / ( rows - 1 );
            for ( int k = 0; k < 4; ++k ) m.colors[i * 4 + k] = 255;
            weigh( pos[i].x, pos[i].y, &m.boneIds[i * 4], &m.boneWeights[i * 4] );
        }
    int t = 0;
    for ( int r = 0; r + 1 < rows; ++r )
        for ( int c = 0; c + 1 < cols; ++c )
        {
            const int a = r * cols + c, b = a + 1, d = a + cols, e = d + 1;
            for ( int i : { a, d, b, b, d, e } ) m.indices[t++] = (unsigned short)i;
        }
    UploadMesh( &m, false );
    Ledger::book().enter( m );   // freed with its figure, or with the place
    FigureDrape out;
    out.m_mesh = m;
    out.m_surface = m_surfaces.m_cloth;
    out.m_tint = { colour.r / 255.0f, colour.g / 255.0f, colour.b / 255.0f, 0.0f };
    m_drapes.push_back( out );
}

FigureGear GearKit::build()
{
    FigureGear gear;
    const int  surface[] = { m_surfaces.m_cloth, m_surfaces.m_metal, m_surfaces.m_dark,
                             m_surfaces.m_rust,  m_surfaces.m_brass, m_surfaces.m_glow };
    for ( auto &[key, b] : m_batches )
        for ( Mesh mesh : b.m_shapes.build() )
        {
            FigurePiece p;
            p.m_mesh = mesh;
            p.m_surface = surface[(int)b.m_what];
            p.m_bone = b.m_bone;
            p.m_tint = { 1.0f, 1.0f, 1.0f, 0.0f };
            p.m_emissive = b.m_glow;
            gear.m_pieces.push_back( p );
        }
    gear.m_drapes = std::move( m_drapes );
    m_batches.clear();
    m_drapes.clear();
    return gear;
}

}   // namespace spaceopera
