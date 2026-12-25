/**
 * @file GameExtras.cpp
 * @brief The people who belong to a place's sets (Level::m_extras): guests at a table, somebody at a window, sleepers
 *        under their blankets, the drowned adrift. Whole persons like everybody else (GameSkin.cpp), but they take no
 *        part: nobody bumps into them, talks to them or threatens them.
 * @author Rene Weller
 */
#include "Game.h"
#include "GameShared.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>

namespace spaceopera
{

using namespace play;

namespace
{

constexpr int   InBall = 3;           ///< how many drift in a ball of water near somebody adrift
constexpr float BallReach = 18.0f;    ///< ... if one hangs within this distance (m)
constexpr float BallLeast = 1.3f;     ///< ... and is no smaller than this (its radius)
constexpr float Lying = -PI * 0.5f;   ///< a standing body laid on its back

}   // namespace

void Game::castExtras()
{
    m_extras.clear();
    if ( !m_skins ) return;
    auto cast = [&]( const Level::Extra &e, unsigned seed ) -> Person &
    {
        m_extras.emplace_back();
        Person &q = m_extras.back();
        q.m_pos = { e.m_frame.m12, e.m_frame.m13, e.m_frame.m14 };
        q.m_yaw = atan2f( e.m_frame.m8, e.m_frame.m10 );
        q.m_look = e.m_size < 0.8f ? 8 : 6 + (int)( seed % 2 );
        q.m_sit = q.m_down = 0.0f;
        q.m_chair = e.m_pose == Level::Extra::PoseE::SIT ? 1.0f : 0.0f;
        q.m_seat = q.m_pos.y;
        dressPerson( q, seed * 7919u + 29u );
        if ( e.m_size >= 0.8f )
        {
            // In the clothes the set gives them, as the crowd's are tinted.
            const Vector3 k = { e.m_coat.r / 255.0f, e.m_coat.g / 255.0f, e.m_coat.b / 255.0f };
            const float   top = fmaxf( 0.05f, fmaxf( k.x, fmaxf( k.y, k.z ) ) );
            q.m_dressTint = Vector3Add( Vector3Scale( k, 0.75f / top ), { 0.25f, 0.25f, 0.25f } );
        }
        q.m_rest = e.m_pose;
        q.m_framed = e.m_pose >= Level::Extra::PoseE::LIE;
        q.m_frame = e.m_frame;
        return q;
    };
    unsigned seed = 1;
    for ( const Level::Extra &e : m_level.m_extras ) cast( e, seed++ );
    // Where one drifts through a room, others are in the nearest ball of water.
    for ( const Level::Extra &e : m_level.m_extras )
    {
        if ( e.m_pose != Level::Extra::PoseE::DRIFT ) continue;
        const Vector3 at = { e.m_frame.m12, e.m_frame.m13, e.m_frame.m14 };
        int           best = -1;
        float         near = BallReach;
        for ( size_t i = 0; i < m_waters.size(); ++i )
        {
            const float d = Vector3Distance( m_waters[i].m_c, at );
            if ( m_waters[i].m_r >= BallLeast && d < near ) near = d, best = (int)i;
        }
        for ( int k = 0; best >= 0 && k < InBall; ++k )
        {
            const Water &w = m_waters[best];
            const float  a = 2.1f * k + 0.6f, out = 0.42f * w.m_r;
            Level::Extra in = e;
            in.m_frame = MatrixMultiply(
                MatrixMultiply( MatrixRotateX( 0.7f * sinf( 2.3f * k + 1.0f ) ), MatrixRotateY( a + 1.9f ) ),
                MatrixTranslate( w.m_c.x + out * cosf( a ), w.m_c.y + 0.3f * w.m_r * ( k - 1 ),
                                 w.m_c.z + out * sinf( a ) ) );
            in.m_coat = k == 0 ? Color{ 96, 112, 128, 255 } : k == 1 ? Color{ 150, 122, 92, 255 } : Color{ 92, 110, 88, 255 };
            in.m_size = k == 2 ? 0.7f : 1.0f;
            cast( in, seed++ );
        }
    }
}

void Game::updateExtras( float dt )
{
    for ( size_t i = 0; i < m_extras.size(); ++i )
    {
        Person &q = m_extras[i];
        if ( q.m_body < 0 || !posed( q.m_pos ) ) continue;
        const unsigned h = (unsigned)( i + 5 ) * 2654435761u;
        const char    *clip = "Idle_Loop";
        if ( q.m_chair > 0.5f )
            clip = ( ( h >> 8 ) + (unsigned)( m_time / 11.0f ) ) % 3 == 0 ? "Sitting_Talking_Loop" : "Sitting_Idle_Loop";
        else if ( q.m_rest == Level::Extra::PoseE::STAND && ( ( h >> 12 ) + (unsigned)( m_time / ( 11.0f + ( h >> 20 ) % 7 ) ) ) % 3 == 0 )
            clip = "Idle_FoldArms_Loop";
        const SkinModel &m = personModel( q );
        m.play( q.m_skin, m_clip[clip], 0.4f );
        const bool idle = q.m_rest >= Level::Extra::PoseE::HANG;
        m.advance( q.m_skin, idle ? 0.45f * dt : dt );   // sleep breathes slowly
        if ( !idle ) standAbout( q, h, Vector3Distance( q.m_pos, m_pos ) < 4.0f, dt );
    }
}

void Game::poseExtras( std::vector<Drawable> &out )
{
    for ( Person &q : m_extras )
        if ( q.m_body >= 0 && posed( q.m_pos ) ) poseSkin( q, out );
}

void Game::rest( const Person &q, const SkinModel &m, std::vector<Transform> &pose ) const
{
    auto        turn = [&]( const char *bone, Vector3 axis, float angle )
    {
        const int b = m.bone( bone );
        if ( b >= 0 ) m.turn( pose, b, QuaternionFromAxisAngle( axis, angle ), pose[b].translation );
    };
    const Vector3 x = { 1.0f, 0.0f, 0.0f }, z = { 0.0f, 0.0f, 1.0f };
    if ( q.m_rest == Level::Extra::PoseE::HANG )
    {
        // Nobody holds the head up any more.
        turn( "spine_02", x, 0.14f );
        turn( "neck_01", x, 0.62f );
        return;
    }
    if ( q.m_rest == Level::Extra::PoseE::CURL )
    {
        // The knees drawn up, the hands before the face.
        turn( "spine_01", x, 0.3f );
        turn( "neck_01", x, 0.15f );
        for ( const char *b : { "thigh_l", "thigh_r" } ) turn( b, x, b[6] == 'l' ? -1.05f : -1.25f );
        for ( const char *b : { "calf_l", "calf_r" } ) turn( b, x, b[5] == 'l' ? 1.45f : 1.6f );
        for ( const char *b : { "upperarm_l", "upperarm_r" } ) turn( b, x, -0.65f );
        for ( const char *b : { "lowerarm_l", "lowerarm_r" } ) turn( b, x, -1.6f );
        return;
    }
    if ( q.m_rest != Level::Extra::PoseE::DRIFT ) return;
    // Weightless and without a will: the arms rise before the chest, the hips and knees give, the head rolls; all of it
    // stirs a little.
    const float t = 0.35f * m_time + 1.7f * q.m_pos.x + 2.3f * q.m_pos.y, s = 0.09f * sinf( t ), u = 0.09f * sinf( 0.73f * t );
    turn( "spine_01", x, 0.16f + 0.4f * s );
    turn( "neck_01", x, -0.35f + u );
    turn( "neck_01", z, 0.3f + s );
    turn( "thigh_l", x, -0.62f + s );
    turn( "thigh_r", x, -0.25f + u );
    turn( "thigh_l", z, 0.12f );
    turn( "thigh_r", z, -0.16f );
    turn( "calf_l", x, 0.95f + u );
    turn( "calf_r", x, 0.55f + s );
    turn( "upperarm_l", z, 0.75f + s );
    turn( "upperarm_r", z, -0.95f + u );
    turn( "upperarm_l", x, -0.75f + u );
    turn( "upperarm_r", x, -0.45f + s );
    turn( "lowerarm_l", x, -0.55f + s );
    turn( "lowerarm_r", x, -0.4f + u );
}

Matrix Game::laid( const Person &q, const SkinModel &m ) const
{
    // On the back, the head towards the frame's +z, the middle of the body in its origin; one adrift sways and turns.
    const float tall = m.m_body.bindPose[m.head()].translation.y + 0.2f;
    Matrix      p = MatrixMultiply( MatrixTranslate( 0.0f, -0.5f * tall, 0.0f ),
                                    MatrixMultiply( MatrixScale( q.m_scale, q.m_scale, q.m_scale ),
                                                    MatrixMultiply( MatrixRotateX( Lying ), MatrixRotateY( PI ) ) ) );
    if ( q.m_rest == Level::Extra::PoseE::CURL )
        p = MatrixMultiply( p, MatrixMultiply( MatrixRotateZ( q.m_look % 2 ? 1.35f : -1.35f ),
                                               MatrixTranslate( 0.0f, 0.0f, -0.12f * tall * q.m_scale ) ) );
    if ( q.m_rest == Level::Extra::PoseE::DRIFT )
    {
        const float t = 0.21f * m_time + 1.3f * q.m_pos.x;
        p = MatrixMultiply( p, MatrixMultiply( MatrixRotateX( 0.1f * sinf( 1.7f * t ) ),
                                               MatrixMultiply( MatrixRotateY( 0.35f * sinf( 0.6f * t ) ),
                                                               MatrixTranslate( 0.0f, 0.09f * sinf( 2.1f * t ), 0.0f ) ) ) );
    }
    return MatrixMultiply( p, q.m_frame );
}

}   // namespace spaceopera
