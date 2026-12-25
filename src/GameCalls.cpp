/**
 * @file GameCalls.cpp
 * @brief What the people who fight shout: they report the hero, call the attack, tell the others that they go round the
 *        side, wait, take cover or hold a ledge, warn of a blast, curse over a comrade's death or their own wound, lose
 *        sight, ask for help -- and answer each other over the squad's radio. Every call says what is really happening
 *        (GameTactics.cpp decides it). The recordings: assets/voice/<language>/calls, made by tools/make_calls.py.
 *        Nothing here touches the fight itself, and the choices are drawn from numbers of their own.
 * @author Rene Weller
 */
#include "Game.h"
#include "GameShared.h"
#include "Text.h"

#include <raymath.h>

#include <algorithm>
#include <cmath>
#include <ctime>
#include <sstream>

namespace spaceopera
{

using namespace play;

namespace
{

/** @brief How a kind of call behaves (Game::CallE, in that order). */
struct CallKind
{
    const char *m_name;     ///< the recordings' name
    float       m_again;    ///< seconds until anybody says the like again
    float       m_chance;   ///< how often it is said when there is reason to
    bool        m_mates;    ///< only to somebody: another one must be near
    bool        m_urgent;   ///< waits less long after the last call
    float       m_answer;   ///< how often another one answers
};
constexpr CallKind Kinds[] = {
    { "spot", 25.0f, 0.55f, false, true, 0.35f },     // the hero is seen
    { "attack", 30.0f, 0.3f, false, false, 0.0f },   // a burst or a blow is coming
    { "flank", 40.0f, 0.4f, true, false, 0.4f },    // round the side
    { "wait", 45.0f, 0.4f, true, false, 0.4f },     // not alone
    { "cover", 40.0f, 0.35f, true, false, 0.25f },    // behind something
    { "high", 60.0f, 0.5f, true, false, 0.4f },     // up on a ledge
    { "blast", 40.0f, 0.4f, true, true, 0.0f },      // a grenade, a crawler's fuse
    { "down", 30.0f, 0.4f, false, true, 0.0f },     // a comrade has fallen
    { "hurt", 25.0f, 1.0f, false, true, 0.0f },      // wounded, in words
    { "weak", 45.0f, 0.5f, true, false, 0.4f },     // hardly standing
    { "lost", 45.0f, 0.5f, false, false, 0.25f },    // where is the hero?
    { "press", 90.0f, 0.5f, true, false, 0.0f },    // the hero is nearly down
    { "reply", 2.0f, 1.0f, true, true, 0.0f },      // over the radio
};
constexpr float Hears = 19.0f;         ///< m from the camera's target: beyond it nobody is worth hearing
constexpr float Mates = 13.0f;         ///< m within which one speaks to another
constexpr float Unsaid = 180.0f;       ///< s before the same words come again, from anybody
constexpr float Pause = 7.0f;          ///< s of nobody calling after a call, at least (and up to nine more)
constexpr float OwnWords = 1.7f;       ///< so much likelier where the kind of enemy has words of its own for it ...
constexpr float Common = 0.8f;         ///< ... and where it has only everybody's
constexpr float Pressing = 5.0f;       ///< by so much sooner what is urgent may be said
constexpr int   Throats = 6;           ///< the ordinary voices (a, b, c, e, f, g) ...
constexpr char  Voice[] = "abcefg";
constexpr char  Big[] = "dh";          ///< ... and the two of the big ones in armour

}   // namespace

float Game::callRnd()
{
    m_callSeed = m_callSeed * 1664525u + 1013904223u;
    return (float)( m_callSeed >> 8 ) / 16777216.0f;
}

std::string Game::foeKind( const Foe &f ) const
{
    std::string kind = foeNoun( f ) + 4;   // "foe.netter", "foe.baton.security", "foe.eel.1"
    return kind.substr( 0, kind.find( '.' ) );
}

Game::FoeVoice Game::foeVoice( const Foe &f ) const
{
    FoeVoice v;
    if ( f.m_kind == FoeE::TAXATOR ) return v;
    auto at = m_foeVoices.find( foeKind( f ) );
    if ( at != m_foeVoices.end() ) v = at->second;
    v.m_pitch *= 0.95f + 0.1f * (float)( f.m_id * 37 % 11 ) / 10.0f;   // two of one voice are still two
    return v;
}

char Game::callVoice( const Foe &f ) const
{
    // For good its own, one of its kind's; neighbours (their numbers follow each other) never the same.
    if ( f.m_kind == FoeE::TAXATOR ) return Big[f.m_id % 2];
    const std::string own = foeVoice( f ).m_voices;
    if ( !own.empty() ) return own[f.m_id % own.size()];
    return f.m_kind == FoeE::HEAVY ? Big[f.m_id % 2] : Voice[f.m_id % Throats];
}

std::string Game::callPeople() const
{
    return m_level.m_faction.empty() ? "skimmers" : m_level.m_faction;
}

void Game::loadCalls()
{
    // Which recordings there are: "<voice>_<what>[.<whose people>|.<kind of enemy>].<n>".
    const std::string lang = language();
    if ( m_callLang == lang ) return;
    m_callLang = lang;
    m_callLines.clear();
    m_callDir = m_assets + "/voice/" + lang + "/calls/";
    if ( !DirectoryExists( m_callDir.c_str() ) ) m_callDir = m_assets + "/voice/de/calls/";
    if ( !DirectoryExists( m_callDir.c_str() ) ) return;
    FilePathList files = LoadDirectoryFilesEx( m_callDir.c_str(), ".ogg", false );
    for ( unsigned i = 0; i < files.count; ++i )
    {
        const std::string name = GetFileNameWithoutExt( files.paths[i] );
        const size_t      dot = name.rfind( '.' );
        if ( name.size() > 3 && name[1] == '_' && dot != std::string::npos )
            m_callLines[name.substr( 0, dot )].push_back( name.substr( 2 ) );
    }
    UnloadDirectoryFiles( files );
}

void Game::loadFoeVoices()
{
    // (Else every place would begin with the same words.)
    m_callSeed = (unsigned)time( nullptr ) * 2654435761u;
    static const std::map<std::string, Audio::MaskE> masks = {
        { "helmet", Audio::MaskE::HELMET },   { "open", Audio::MaskE::OPEN },   { "breather", Audio::MaskE::BREATHER },
        { "suit", Audio::MaskE::SUIT },       { "radio", Audio::MaskE::RADIO }, { "speaker", Audio::MaskE::SPEAKER },
        { "glass", Audio::MaskE::GLASS } };
    char *text = LoadFileText( ( m_assets + "/voice/foes.txt" ).c_str() );
    if ( !text ) return;
    std::istringstream in( text );
    UnloadFileText( text );
    for ( std::string line; std::getline( in, line ); )
    {
        std::istringstream words( line );
        std::string        kind, mask;
        FoeVoice           v;
        if ( !( words >> kind ) || kind[0] == '#' || !( words >> v.m_voices >> mask >> v.m_pitch ) ) continue;
        auto at = masks.find( mask );
        if ( at != masks.end() ) v.m_mask = at->second;
        m_foeVoices[kind] = v;
    }
}

int Game::callMate( const Foe &f ) const
{
    // The nearest other person who fights with it.
    int   best = -1;
    float near = Mates;
    for ( size_t i = 0; i < m_foes.size(); ++i )
    {
        const Foe &o = m_foes[i];
        if ( &o == &f || !speaks( o ) || !o.m_awake ) continue;
        const float d = Vector3Distance( o.m_pos, f.m_pos );
        if ( d < near ) near = d, best = (int)i;
    }
    return best;
}

bool Game::speaks( const Foe &f ) const
{
    // (The bosses have lines of their own.)
    return human( f ) && f.m_alive && !f.m_hidden && !f.m_freed && f.m_hacked <= 0.0f && f.m_kind != FoeE::TAXATOR &&
           f.m_elite != 2;
}

bool Game::callOut( Foe &f, CallE what )
{
    const CallKind &k = Kinds[(int)what];
    if ( !speaks( f ) || f.m_stun > 0.0f || m_dead || m_finished || m_scene != 0 ) return false;
    if ( m_time < m_callBusy || m_time < m_callNext[(int)what] ) return false;
    // Calls are the exception: most of a fight nobody says a word. Only an answer and a warning come when they must.
    if ( what != CallE::REPLY && what != CallE::BLAST && m_time < m_callQuiet - ( k.m_urgent ? Pressing : 0.0f ) ) return false;
    if ( what != CallE::REPLY && m_time < f.m_callAt ) return false;
    if ( m_line && what != CallE::BLAST ) return false;   // the story is being told
    if ( Vector3Distance( f.m_pos, m_camTarget ) > Hears ) return false;
    const int mate = callMate( f );
    if ( k.m_mates && mate < 0 ) return false;
    loadCalls();
    const std::string stem = std::string( 1, callVoice( f ) ) + "_" + k.m_name;
    const std::string people = stem + "." + callPeople(), kind = stem + "." + foeKind( f );
    if ( callRnd() > k.m_chance * ( m_callLines.count( kind ) ? OwnWords : what == CallE::REPLY ? 1.0f : Common ) )
    {
        m_callNext[(int)what] = m_time + 0.6f * k.m_again;   // (no second try in the next moment)
        return false;
    }
    // Its own people's words, those of its kind and everybody's: the ones not heard for the longest time, its kind's
    // first.
    const std::string *best = nullptr;
    float              oldest = m_time - Unsaid;
    const FoeVoice     own = foeVoice( f );
    for ( const std::string &from : { people, kind, stem } )
    {
        auto at = m_callLines.find( from );
        if ( at == m_callLines.end() ) continue;
        for ( const std::string &line : at->second )
        {
            auto        last = m_callSaid.find( line );
            const bool  fresh = last == m_callSaid.end();
            const float when = ( fresh ? -300.0f : last->second ) - 60.0f * callRnd() - ( from == kind ? 45.0f : 0.0f );
            if ( !fresh && last->second > m_time - Unsaid ) continue;
            if ( when < oldest ) oldest = when, best = &line;
        }
    }
    if ( !best ) return false;
    const float len = m_audio.call( m_callDir, std::string( 1, callVoice( f ) ) + "_" + *best,
                                    Vector3Add( f.m_pos, { 0.0f, foeTall( f ) * 0.9f, 0.0f } ), m_camTarget,
                                    what == CallE::REPLY ? 0.6f : 0.85f, own.m_mask, own.m_pitch );
    m_callSaid[*best] = m_time;
    m_callBusy = m_time + len + 0.1f;
    if ( what != CallE::REPLY ) m_callQuiet = m_time + len + Pause + 9.0f * callRnd();
    m_callNext[(int)what] = m_time + k.m_again * ( 0.8f + 0.5f * callRnd() );
    m_callBy = (int)( &f - m_foes.data() );
    f.m_callAt = m_time + len + 25.0f + 20.0f * callRnd();
    f.m_cryAt = fmaxf( f.m_cryAt, m_time + len );   // not over its own words
    if ( mate >= 0 && callRnd() < k.m_answer )
        m_callPlan.push_back( { m_time + len + 0.15f + 0.35f * callRnd(), mate, CallE::REPLY } );
    return true;
}

void Game::callBlast( Vector3 at )
{
    // Whoever is nearest to where it will go off sees it coming.
    int   best = -1;
    float near = 9.0f;
    for ( size_t i = 0; i < m_foes.size(); ++i )
    {
        const float d = Vector3Distance( m_foes[i].m_pos, at );
        if ( speaks( m_foes[i] ) && m_foes[i].m_awake && d < near ) near = d, best = (int)i;
    }
    if ( best >= 0 ) callOut( m_foes[best], CallE::BLAST );
}

void Game::callFallen( const Foe &f )
{
    // Its own words break off; one who stood near says something a moment later.
    if ( m_callBy == (int)( &f - m_foes.data() ) && m_time < m_callBusy )
    {
        m_audio.stopCall();
        m_callBusy = m_time;
    }
    const int mate = callMate( f );
    if ( mate >= 0 ) m_callPlan.push_back( { m_time + 0.55f + 0.5f * callRnd(), mate, CallE::DOWN } );
}

void Game::beast( Foe &f, BeastE when, float share )
{
    if ( human( f ) || Vector3Distance( f.m_pos, m_camTarget ) > Hears + 6.0f ) return;
    // How soon the same kind is heard so again, how often at all, how loud.
    static constexpr struct
    {
        const char *m_name;
        float       m_again, m_chance, m_volume;
    } Ways[] = { { "_wake", 4.0f, 0.8f, 0.75f },
                 { "_strike", 4.0f, 0.4f, 0.7f },
                 { "_pain", 1.5f, 0.15f, 0.55f },
                 { "_death", 0.3f, 0.85f, 0.85f } };
    const auto       &way = Ways[(int)when];
    const std::string name = foeKind( f ) + way.m_name;
    auto              last = m_beastSaid.find( name );
    if ( last != m_beastSaid.end() && m_time >= last->second && m_time < last->second + way.m_again ) return;
    // (Whoever is hit, only one is heard at a time: the people's cries and theirs share the pause.)
    if ( when == BeastE::PAIN && ( m_time < f.m_cryAt || m_time < m_cryQuiet || callRnd() > way.m_chance + 1.5f * share ) ) return;
    m_beastSaid[name] = m_time;
    if ( when != BeastE::PAIN && callRnd() > way.m_chance ) return;   // (nor the next one of the pack at once)
    if ( when == BeastE::PAIN )
    {
        f.m_cryAt = m_time + 3.0f + 3.0f * callRnd();
        m_cryQuiet = m_time + 2.5f + 2.5f * callRnd();
    }
    // The bigger one of a family is the deeper one.
    const float pitch = ( 1.0f - 0.1f * ( f.m_kind == FoeE::CREATURE ? f.m_tier : 0 ) ) * ( f.m_elite ? 0.9f : 1.0f );
    const float volume = way.m_volume + ( when == BeastE::PAIN ? 0.3f * fminf( 1.0f, 3.0f * share ) : 0.0f );
    if ( m_audio.beast( name, f.m_pos, m_camTarget, volume, pitch ) ) return;
    if ( when == BeastE::WAKE || ( when == BeastE::STRIKE && f.m_kind == FoeE::CREATURE ) )
        m_audio.play( SfxE::CHITTER, f.m_pos, m_camTarget, 0.6f );
}

void Game::updateCalls( float dt )
{
    // What was to be said a little later.
    for ( size_t i = 0; i < m_callPlan.size(); )
    {
        const CallPlan p = m_callPlan[i];
        if ( m_time < p.m_at )
        {
            ++i;
            continue;
        }
        m_callPlan.erase( m_callPlan.begin() + i );
        if ( p.m_foe >= 0 && p.m_foe < (int)m_foes.size() ) callOut( m_foes[p.m_foe], p.m_what );
    }
    if ( m_level.m_peaceful ) return;
    const bool low = m_hp > 0.0f && m_hp < 0.3f * hpMax();
    for ( Foe &f : m_foes )
    {
        if ( f.m_alive && f.m_awake && !f.m_hidden && ( !human( f ) ) )
        {
            // A creature or a machine begins to strike.
            const bool strikes = f.m_state == FoeStateE::WINDUP || f.m_state == FoeStateE::LEAP || f.m_state == FoeStateE::SPIT ||
                                 f.m_aim > 0.0f || f.m_burst > 0 || f.m_swingT >= 0.0f;
            if ( strikes && !f.m_struck ) beast( f, BeastE::STRIKE );
            f.m_struck = strikes;
        }
        if ( !speaks( f ) || !f.m_awake ) continue;
        const float dist = Vector2Distance( { f.m_pos.x, f.m_pos.z }, { m_pos.x, m_pos.z } );
        // Awake and in sight for the first time.
        if ( !f.m_sawHero && ( f.m_los || dist < 5.0f ) )
        {
            f.m_sawHero = true;
            callOut( f, CallE::SPOT );
        }
        // Out of sight for a while, and still near.
        f.m_unseen = f.m_los ? 0.0f : f.m_unseen + dt;
        if ( f.m_sawHero && f.m_unseen > 3.5f && dist < 20.0f && callOut( f, CallE::LOST ) ) f.m_unseen = -12.0f;
        // What it now does with the others.
        if ( f.m_tactic != f.m_toldTactic )
        {
            f.m_toldTactic = f.m_tactic;
            if ( f.m_tactic == 1 ) callOut( f, CallE::WAIT );
            if ( f.m_tactic == 2 ) callOut( f, CallE::COVER );
            if ( f.m_tactic == 4 ) callOut( f, CallE::HIGH );
        }
        if ( f.m_flanks && dist > 4.5f ) callOut( f, CallE::FLANK );
        f.m_flanks = false;
        // An aim, a burst, a blow begins.
        const bool strikes = f.m_aim > 0.0f || f.m_burst > 0 || f.m_swingT >= 0.0f;
        if ( strikes && !f.m_struck && f.m_sawHero ) callOut( f, CallE::ATTACK );
        f.m_struck = strikes;
        if ( f.m_hp < 0.3f * f.m_hpMax && !f.m_toldWeak && callOut( f, CallE::WEAK ) ) f.m_toldWeak = true;
        if ( low && f.m_los && dist < 14.0f ) callOut( f, CallE::PRESS );
    }
    // A crawler's fuse.
    for ( const Foe &f : m_foes )
        if ( f.m_kind == FoeE::BOMBER && f.m_alive && f.m_fuse > 0.6f ) callBlast( f.m_pos );
}

}   // namespace spaceopera
