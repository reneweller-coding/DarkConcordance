/**
 * @file AudioThroats.cpp
 * @brief What comes out of throats: the cries and shouts of people, each through what its kind wears before the mouth
 *        (Audio::MaskE), and the creatures' and machines' own voices.
 * @author Rene Weller
 */
#include "Audio.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace spaceopera
{

namespace
{

constexpr float Tau = 6.2831853f;

/** @brief A filter of the second order (the usual cookbook ones). */
struct Biquad
{
    float m_b0 = 1.0f, m_b1 = 0.0f, m_b2 = 0.0f, m_a1 = 0.0f, m_a2 = 0.0f, m_x = 0.0f, m_y = 0.0f;

    float operator()( float x )
    {
        const float y = m_b0 * x + m_x;
        m_x = m_b1 * x - m_a1 * y + m_y;
        m_y = m_b2 * x - m_a2 * y;
        return y;
    }

    static Biquad of( float b0, float b1, float b2, float a0, float a1, float a2 )
    {
        return { b0 / a0, b1 / a0, b2 / a0, a1 / a0, a2 / a0 };
    }

    static Biquad low( float hz, float rate, float q = 0.707f )
    {
        const float w = Tau * hz / rate, c = cosf( w ), a = sinf( w ) / ( 2.0f * q );
        return of( ( 1 - c ) * 0.5f, 1 - c, ( 1 - c ) * 0.5f, 1 + a, -2 * c, 1 - a );
    }

    static Biquad high( float hz, float rate, float q = 0.707f )
    {
        const float w = Tau * hz / rate, c = cosf( w ), a = sinf( w ) / ( 2.0f * q );
        return of( ( 1 + c ) * 0.5f, -( 1 + c ), ( 1 + c ) * 0.5f, 1 + a, -2 * c, 1 - a );
    }

    static Biquad peak( float hz, float rate, float q, float db )
    {
        const float g = powf( 10.0f, db / 40.0f ), w = Tau * hz / rate, c = cosf( w ), a = sinf( w ) / ( 2.0f * q );
        return of( 1 + a * g, -2 * c, 1 - a * g, 1 + a / g, -2 * c, 1 - a / g );
    }
};

/** @brief The loudness of the loudest 0.2 s. */
float loudest( const std::vector<float> &x, int rate )
{
    const size_t n = std::max<size_t>( 1, std::min<size_t>( x.size(), (size_t)( rate / 5 ) ) );
    float        sum = 0.0f, top = 0.0f;
    for ( size_t i = 0; i < x.size(); ++i )
    {
        sum += x[i] * x[i];
        if ( i >= n ) sum -= x[i - n] * x[i - n];
        top = fmaxf( top, sum );
    }
    return sqrtf( top / n );
}

}   // namespace

void Audio::wear( Wave &w, MaskE mask )
{
    if ( mask == MaskE::HELMET || w.frameCount == 0 || w.sampleRate == 0 ) return;   // recorded in one
    WaveFormat( &w, w.sampleRate, 32, 1 );
    const float  rate = (float)w.sampleRate;
    const size_t said = w.frameCount;
    // (Room for what rings on after the words.)
    const float tail = mask == MaskE::BREATHER ? 0.55f : ( mask == MaskE::GLASS ? 0.6f : ( mask == MaskE::SPEAKER ? 0.22f : 0.05f ) );
    std::vector<float> x( said + (size_t)( tail * rate ), 0.0f );
    std::copy_n( (const float *)w.data, said, x.begin() );
    const float before = loudest( x, (int)rate );
    unsigned    seed = 2463534242u + (unsigned)said;
    auto        noise = [&]
    {
        seed ^= seed << 13, seed ^= seed >> 17, seed ^= seed << 5;
        return (float)( seed >> 8 ) / 8388608.0f - 1.0f;
    };
    // An echo of itself after so many seconds, fed back.
    auto comb = [&]( float seconds, float back, float share )
    {
        std::vector<float> line( std::max<size_t>( 1, (size_t)( seconds * rate ) ), 0.0f );
        size_t             at = 0;
        for ( float &s : x )
        {
            const float old = line[at];
            line[at] = s + back * old;
            at = ( at + 1 ) % line.size();
            s += share * old;
        }
    };
    switch ( mask )
    {
    case MaskE::OPEN:   // nothing before the mouth: the brightness the helmet took
    {
        Biquad air = Biquad::peak( 4200.0f, rate, 0.6f, 7.0f ), box = Biquad::peak( 950.0f, rate, 0.7f, -3.0f );
        for ( float &s : x ) s = box( air( s ) );
        break;
    }
    case MaskE::BREATHER:   // a gas mask: dull, hollow, and one hears it draw breath
    {
        Biquad dull = Biquad::low( 1900.0f, rate, 0.9f ), hollow = Biquad::peak( 540.0f, rate, 1.6f, 8.0f );
        for ( float &s : x ) s = hollow( dull( s ) );
        Biquad     lo = Biquad::high( 500.0f, rate ), hi = Biquad::low( 1500.0f, rate, 1.4f );
        const auto from = said + (size_t)( 0.08f * rate ), count = (size_t)( 0.42f * rate );
        for ( size_t i = 0; i < count && from + i < x.size(); ++i )
            x[from + i] += 0.9f * before * sinf( PI * i / count ) * hi( lo( noise() ) );
        break;
    }
    case MaskE::SUIT:   // a sealed suit: a narrow metal box round the head
    {
        Biquad lo = Biquad::high( 330.0f, rate ), hi = Biquad::low( 2700.0f, rate );
        for ( float &s : x ) s = hi( lo( s ) );
        comb( 0.0026f, 0.55f, 0.6f );
        break;
    }
    case MaskE::SPEAKER:   // a loudspeaker on the armour: driven hard, thrown back by the walls
    {
        Biquad      lo = Biquad::high( 360.0f, rate ), horn = Biquad::peak( 1500.0f, rate, 0.9f, 6.0f ), hi = Biquad::low( 3800.0f, rate );
        const float drive = 2.2f / fmaxf( before, 1e-4f );
        for ( float &s : x ) s = tanhf( drive * hi( horn( lo( s ) ) ) );
        comb( 0.094f, 0.25f, 0.24f );
        break;
    }
    case MaskE::RADIO:   // only over the air: a narrow band, a hiss under it, a click before and after
    {
        Biquad      lo = Biquad::high( 520.0f, rate, 0.9f ), hi = Biquad::low( 2500.0f, rate, 0.9f ), h = Biquad::high( 900.0f, rate );
        const float drive = 1.6f / fmaxf( before, 1e-4f );
        const float click = 0.004f * rate;
        for ( size_t i = 0; i < x.size(); ++i )
        {
            const float edge = expf( -(float)i / click ) + ( i > said ? expf( -(float)( i - said ) / click ) : 0.0f );
            x[i] = tanhf( drive * hi( lo( x[i] ) ) ) + ( i < said + (size_t)click ? 0.05f : 0.0f ) * h( noise() ) + 0.5f * edge * h( noise() );
        }
        break;
    }
    case MaskE::GLASS:   // not quite there: it wavers, and rings on
    {
        for ( size_t i = 0; i < x.size(); ++i ) x[i] *= 0.68f + 0.32f * sinf( Tau * 58.0f * i / rate );
        comb( 0.037f, 0.5f, 0.35f );
        comb( 0.053f, 0.5f, 0.35f );
        comb( 0.0716f, 0.45f, 0.3f );
        Biquad air = Biquad::high( 240.0f, rate );
        for ( float &s : x ) s = air( s );
        break;
    }
    default: break;
    }
    // As loud as it was, and never over the edge.
    const float gain = before / fmaxf( loudest( x, (int)rate ), 1e-5f );
    for ( float &s : x )
    {
        s *= gain;
        if ( fabsf( s ) > 0.7f ) s = copysignf( 0.7f + 0.25f * tanhf( ( fabsf( s ) - 0.7f ) / 0.25f ), s );
    }
    const size_t fade = std::min<size_t>( x.size(), (size_t)( 0.02f * rate ) );
    for ( size_t i = 0; i < fade; ++i ) x[x.size() - 1 - i] *= (float)i / fade;
    MemFree( w.data );
    w.data = MemAlloc( (unsigned)( x.size() * sizeof( float ) ) );
    std::copy( x.begin(), x.end(), (float *)w.data );
    w.frameCount = (unsigned)x.size();
}

void Audio::throat( const Wave &w, MaskE mask, Vector3 at, Vector3 listener, float volume, float pitch )
{
    // A slot that is silent, else the one that has sounded longest.
    int slot = m_nextThroat;
    for ( int i = 0; i < Throats; ++i )
        if ( !IsSoundPlaying( m_throats[( m_nextThroat + i ) % Throats] ) )
        {
            slot = ( m_nextThroat + i ) % Throats;
            break;
        }
    m_nextThroat = ( slot + 1 ) % Throats;
    if ( m_throats[slot].frameCount > 0 ) UnloadSound( m_throats[slot] );
    Wave own = WaveCopy( w );
    wear( own, mask );
    m_throats[slot] = LoadSoundFromWave( own );
    UnloadWave( own );
    place( m_throats[slot], at, listener, volume, pitch );
}

void Audio::loadThroats()
{
    for ( int v = 0; v < CryVoices; ++v )
        for ( int d = 0; d < 2; ++d )
            for ( int t = 0; t < CryTakes; ++t )
            {
                const std::string file =
                    m_assets + TextFormat( "/sound/cry_%c_%s_%d.ogg", 'a' + v, d ? "death" : "pain", t + 1 );
                if ( FileExists( file.c_str() ) ) m_cries[v][d][t] = LoadWave( file.c_str() );
            }
}

void Audio::unloadThroats()
{
    for ( auto &voice : m_cries )
        for ( auto &kind : voice )
            for ( Wave &take : kind )
                if ( take.frameCount > 0 ) UnloadWave( take ), take = {};
    for ( auto &[name, beast] : m_beasts )
        for ( Wave &take : beast.m_takes ) UnloadWave( take );
    m_beasts.clear();
    for ( Sound &one : m_throats )
        if ( one.frameCount > 0 ) UnloadSound( one ), one = {};
    for ( Sound &shout : m_calls )
        if ( shout.frameCount > 0 ) UnloadSound( shout ), shout = {};
}

void Audio::cry( int voice, bool death, Vector3 at, Vector3 listener, float volume, MaskE mask, float pitch )
{
    if ( s_notes && voice >= 0 && voice < CryVoices )
        note( TextFormat( "cry_%c_%s", 'a' + voice, death ? "death" : "pain" ), at, listener, volume );
    if ( !m_on || voice < 0 || voice >= CryVoices ) return;
    // One of the takes not heard for the longest time.
    const Wave *best = nullptr;
    int         oldest = m_criesHeard + 1, *heard = nullptr;
    for ( int t = 0; t < CryTakes; ++t )
    {
        const Wave &take = m_cries[voice][death ? 1 : 0][t];
        if ( take.frameCount == 0 ) continue;
        int      &when = m_criedAt[voice][death ? 1 : 0][t];
        const int age = when - rand() % 6;
        if ( age < oldest ) oldest = age, best = &take, heard = &when;
    }
    if ( !best ) return;
    *heard = ++m_criesHeard;
    throat( *best, mask, at, listener, volume, pitch * ( 0.96f + 0.08f * ( rand() % 100 ) / 100.0f ) );
}

bool Audio::beast( const std::string &name, Vector3 at, Vector3 listener, float volume, float pitch )
{
    // Read from its files the first time.
    auto [found, fresh] = m_beasts.try_emplace( name );
    Beast &b = found->second;
    if ( fresh )
        for ( int n = 1; n <= 4; ++n )
        {
            const std::string file = m_assets + "/sound/foes/" + name + TextFormat( "_%d.ogg", n );
            if ( !FileExists( file.c_str() ) ) break;
            Wave w = LoadWave( file.c_str() );
            if ( w.frameCount > 0 ) b.m_takes.push_back( w );
        }
    if ( b.m_takes.empty() ) return false;
    if ( s_notes ) note( ( "beast:" + name ).c_str(), at, listener, volume );
    if ( m_on )
        throat( b.m_takes[b.m_turn++ % b.m_takes.size()], MaskE::HELMET, at, listener, volume,
                pitch * ( 0.95f + 0.1f * ( rand() % 100 ) / 100.0f ) );
    return true;
}

float Audio::call( const std::string &dir, const std::string &name, Vector3 at, Vector3 listener, float volume, MaskE mask,
                   float pitch )
{
    const std::string file = dir + name + ".ogg";
    if ( !m_on && !s_notes ) return 1.2f;
    Wave w = LoadWave( file.c_str() );
    if ( w.sampleRate == 0 || w.frameCount == 0 ) return 0.0f;
    const float len = (float)w.frameCount / w.sampleRate / pitch;
    if ( s_notes )
    {
        const size_t lang = dir.rfind( "/voice/" );
        note( TextFormat( "call:%s%s", dir.c_str() + ( lang == std::string::npos ? 0 : lang + 7 ), name.c_str() ), at,
              listener, volume );
    }
    if ( m_on )
    {
        Sound &slot = m_calls[m_nextCall];
        m_nextCall = ( m_nextCall + 1 ) % Calls;
        if ( slot.frameCount > 0 ) UnloadSound( slot );
        wear( w, mask );
        slot = LoadSoundFromWave( w );
        // (place() takes the effects' share; a shout goes by the voices' slider.)
        place( slot, at, listener, volume * m_voiceVolume / fmaxf( m_effectVolume, 0.01f ), pitch );
    }
    UnloadWave( w );
    return len;
}

void Audio::stopCall()
{
    Sound &last = m_calls[( m_nextCall + Calls - 1 ) % Calls];
    if ( m_on && last.frameCount > 0 ) StopSound( last );
}

}   // namespace spaceopera
