/**
 * @file Audio.h
 * @brief Sound effects synthesised at start (no sample files): the Gauss rifle, hits, the lice, the press, steam,
 *        explosions, pickups; played with distance and panning. The background of a place is a recorded loop
 *        (assets/sound/amb_<name>.ogg, made by tools/make_audio.py) or, without one, synthesised. Spoken lines are
 *        played from assets/voice when they exist. The device is opened once by the program (the music lives on
 *        across levels).
 * @author Rene Weller
 */
#pragma once

#include <raylib.h>

#include <map>
#include <string>
#include <vector>

namespace spaceopera
{

/** @brief The sound effects. */
enum class SfxE : int
{
    SHOT,       ///< the Gauss rifle
    HIT,        ///< a slug on metal
    CHITTER,    ///< a louse noticing you
    LEAP,       ///< a louse leaping
    POP,        ///< a louse bursting
    SPIT,       ///< the welder spitting
    SIZZLE,     ///< molten metal landing
    SLAM,       ///< the press's ram
    KLAXON,     ///< the press's warning
    BURST,      ///< a coolant tank bursting
    BOOM,       ///< an explosion
    PICKUP,     ///< scrap or a stim taken
    CAPSULE,    ///< a rescue capsule wakes
    JUMP,       ///< the suit's jump servos
    LAND,       ///< landing
    HURT,       ///< taking damage
    OVERHEAT,   ///< the rifle overheats
    STIM,       ///< a stim injected
    SWING,      ///< a hammer or baton cutting the air
    SMASH,      ///< the hammer landing
    BLOCK,      ///< something on Dorra's shield
    ZAP,        ///< a boarder's carbine
    THRUST,     ///< the ship's dodge: the hull groans
    GUNSHOT,    ///< one heavy shot (the last scene)
    FALL,       ///< a body falling
    THROW,      ///< a blast bolt thrown
    DOOR,       ///< a door sliding open: a hiss, the servo, a clunk
    CRACKLE,    ///< a suit's power cell shorting out: sparks
    SWARM,      ///< Ione's drones cutting: a whirr of many small rotors
    HACK,       ///< a machine taken over: a chirp down the maintenance line
    FLESH,      ///< a hit on a person: wet
    BODY,       ///< a body in armour falling on a deck
    COUNT       ///< number of effects
};

/** @brief The sound. */
class Audio
{
public:
    /**
     * @brief Synthesises the effects and starts the background (the device must be open).
     * @param[in] on        false: stay silent (tests, pictures)
     * @param[in] ambience  the background: assets/sound/amb_<ambience>.ogg, else synthesised ("ship", "suit",
     *                      "water", otherwise Velm's hum)
     * @param[in] assets    the assets folder
     */
    void init( bool on, const std::string &ambience = "tunnels", const std::string &assets = "" );

    /** @brief Lets go of the effects and the background. */
    void shutdown();

    /**
     * @brief Writes every synthesised effect and background as a WAV (to level recorded sounds against them).
     * @param[in] dir  the folder
     */
    /**
     * @brief Notes every effect and cry with its time, loudness and side instead of a device (--raw: the film's sound
     *        is mixed from it afterwards; works muted).
     * @param[in] file An open file, null to stop; one line each: seconds, name, volume, pan (0 left, 1 right).
     */
    static void notes( FILE *file ) { s_notes = file; }
    static void notesAt( float seconds ) { s_notesAt = seconds; }   ///< the film's time for the lines to come
    static void dump( const std::string &dir );

    /**
     * @brief Plays an effect at a place.
     * @param[in] s         the effect
     * @param[in] at        where it happens
     * @param[in] listener  where the ears are (the camera's target)
     * @param[in] volume    loudness 0..1
     */
    void play( SfxE s, Vector3 at, Vector3 listener, float volume = 1.0f );

    /** @brief What somebody speaks through (assets/voice/foes.txt). */
    enum class MaskE : int
    {
        HELMET,     ///< a closed helmet (as recorded)
        OPEN,       ///< nothing before the mouth
        BREATHER,   ///< a gas mask: dull, hollow, with its breath
        SUIT,       ///< a sealed pressure suit
        SPEAKER,    ///< a loudspeaker on heavy armour
        RADIO,      ///< only over the air
        GLASS       ///< not quite there: a wavering voice that rings on
    };
    /**
     * @brief Changes a recording as what is worn before the mouth changes it (as loud as before).
     * @param[in,out] w    the recording
     * @param[in]     mask what is worn
     */
    static void wear( Wave &w, MaskE mask );

    /**
     * @brief A person's cry (assets/sound/cry_<voice>_<pain|death>_<n>.ogg, made by tools/make_calls.py).
     * @param[in] voice     whose: 0 .. CryVoices - 1 (tools/calls.json's a .. h)
     * @param[in] death     the last one, else of pain
     * @param[in] at        where
     * @param[in] listener  where the ears are
     * @param[in] volume    loudness 0..1
     * @param[in] mask      what is worn before the mouth
     * @param[in] pitch     1: as recorded
     */
    void cry( int voice, bool death, Vector3 at, Vector3 listener, float volume, MaskE mask, float pitch );

    /**
     * @brief A creature's or a machine's own voice (assets/sound/foes/<name>_<n>.ogg, made by tools/make_beasts.py).
     * @param[in] name      <kind>_<wake|strike|pain|death>
     * @param[in] at        where
     * @param[in] listener  where the ears are
     * @param[in] volume    loudness 0..1
     * @param[in] pitch     1: as recorded, below 1 for a bigger one
     * @return false: there is no such recording
     */
    bool beast( const std::string &name, Vector3 at, Vector3 listener, float volume, float pitch );

    /**
     * @brief Something shouted in the fight, read from its file as it is wanted.
     * @param[in] dir       the folder of the recordings
     * @param[in] name      the file without its extension
     * @param[in] at        where
     * @param[in] listener  where the ears are
     * @param[in] volume    loudness 0..1 (the voices' slider applies)
     * @param[in] mask      what is worn before the mouth
     * @param[in] pitch     1: as recorded
     * @return how long it takes in seconds
     */
    float call( const std::string &dir, const std::string &name, Vector3 at, Vector3 listener, float volume, MaskE mask,
                float pitch );
    /** @brief Breaks off the last call (whoever shouted it has fallen). */
    void stopCall();

    /** @brief Keeps the ambience running (call every frame). */
    void update();

    /**
     * @brief Plays a spoken line if its file exists.
     * @param[in] path  the file without extension (.ogg, .wav and .mp3 are tried)
     * @return its length in seconds, 0 if there is none
     */
    float voice( const std::string &path );

    /** @brief Stops the spoken line (a conversation closed or moved on). */
    void stopVoice();

    bool  m_on = false;            ///< sound is running
    float m_muffle = 1.0f;         ///< what reaches the ears (out in a vacuum only what the suit carries)
    float m_yaw = 0.0f;            ///< the camera's turn (radians), so left and right follow the screen
    float m_voiceVolume = 1.0f;    ///< the voices' share (the menu's slider)
    float m_effectVolume = 1.0f;   ///< the effects' and the background's share

private:
    /// Writes one line of the notes: what sounds, as loud and as far to the side as place() would play it.
    void note( const char *name, Vector3 at, Vector3 listener, float volume ) const;
    static inline FILE *s_notes = nullptr;     ///< where the notes go (--raw), null without
    static inline float s_notesAt = 0.0f;      ///< the film's time in seconds
    /** @brief Plays a sound at a place: fainter with the distance, left or right of the camera. */
    void place( Sound &snd, Vector3 at, Vector3 listener, float volume, float pitch );

    static constexpr int CryVoices = 8;   ///< the persons' voices
    static constexpr int CryTakes = 6;    ///< takes of each at most
    /** @brief One kind of sound of a creature: its takes, heard in turn. */
    struct Beast
    {
        std::vector<Wave> m_takes;
        unsigned          m_turn = 0;
    };
    void loadThroats();     ///< reads the cries
    void unloadThroats();
    /** @brief A recording as its kind of enemy sounds, in a slot of its own. */
    void throat( const Wave &w, MaskE mask, Vector3 at, Vector3 listener, float volume, float pitch );
    std::string          m_assets;            ///< the assets folder
    static constexpr int Throats = 10;        ///< cries and creatures' voices that can sound at once
    Sound                m_throats[Throats] = {};
    int                  m_nextThroat = 0;
    std::map<std::string, Beast> m_beasts;    ///< by name, read when first wanted
    Wave                 m_cries[CryVoices][2][CryTakes] = {};     ///< [voice][pain, death][take]
    int                  m_criedAt[CryVoices][2][CryTakes] = {};   ///< when each was heard last (counted in cries)
    int                  m_criesHeard = 0;
    static constexpr int Calls = 4;         ///< shouts that can sound at once
    Sound                m_calls[Calls] = {};
    int                  m_nextCall = 0;    ///< the slot after the last one's
    static constexpr int Voices = 6;   ///< copies of each effect that can play at once
    Sound                m_sounds[(int)SfxE::COUNT][Voices] = {};
    int                  m_next[(int)SfxE::COUNT] = {};
    Sound                m_ambience = {};   ///< the synthesised background
    Music                m_bed = {};        ///< ... or the recorded one
    bool                 m_hasBed = false;
    Sound                m_voice = {};
    bool                 m_hasVoice = false;
};

}   // namespace spaceopera
