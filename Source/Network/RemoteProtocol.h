#pragma once

namespace WFSNetwork
{

// Version of the OSC remote-control protocol spoken with the Android "WFS Control"
// app. Bumped whenever the contract changes incompatibly (addresses, type tags,
// argument order). Exchanged in the handshake: /remote/ping carries ",ii"
// (sequence, version) and the tablet answers /remote/pong ",ii" (sequence,
// version), so both sides can surface a mismatch instead of silently dropping
// unrecognized messages.
//
// History:
//   1 — implicit version of the original protocol (version-less ",i" ping/pong)
//   2 — versioned ping/pong, /remote/dumpBegin start-of-dump marker, dump
//       sequence number appended to /remote/stateComplete
//   3 — /remote/vis/* visualisation mirroring (config, outputArrays, selection,
//       delays/levels rows) and tablet-side /remote/vis/pin
//   4 — /remote/channelList: the live channel numbers in display order, each
//       paired with its mono/stereo flag. It replaces the channel count as the
//       tablet's enumeration source, because a permanent channel number is no
//       longer an index: deletes leave gaps and a drag-reorder puts the numbers
//       out of ascending order, so enumerating 1..count both demands channels
//       that do not exist and hides ones that do. Also /remoteInput/stereoWidth
//       and /remoteInput/stereoAxisOffset.
//   Still 4 — additive, no bump: an older peer drops an unknown address at its
//       catch-all with no side effect, the reasoning /remote/channelList
//       shipped under.
//       - /remoteInput/inputColour (the stored 24-bit RGB, -1 = derived hue)
//         and /remoteInput/stereoAxisLock.
//       - tablet -> desktop /remote/vis/request [",i" pin, optional]: the
//         desktop answers that tablet only with config + outputArrays +
//         selection + rows (and its pinned rows), without a dump or a
//         selection change. The int restates the tablet's pin (0 = none);
//         a tablet's requests less than 250 ms apart are dropped.
//       - a full state dump (requestResync, config reload) is followed by the
//         same vis state; the dump itself carries only the vis config.
//       - the vis state (config + outputArrays + selection + rows + pinned
//         rows) is repeated to every tablet once 2 s pass with nothing sent,
//         so it no longer goes out only on change.
//       - /remote/vis/delays and /remote/vis/levels travel as two datagrams
//         (one-element bundles, <= 860 B at 128 outputs + 32 reverbs) instead
//         of one bundle, which was IP-fragmented on large rigs. Receivers
//         already took the two independently.
//       - /remoteInput/stereoWidth, stereoAxisOffset, stereoAxisLock and
//         inputColour echo a desktop edit for EVERY channel, not only the
//         tablet's selected one, always as numbers typed by the parameter
//         (",if" width, ",ii" the other three), even after a load left the
//         stored value a string.
//       - the selected channel's echoes never carry a number as ",is": a value
//         a load, a snapshot recall or an undo left as text goes out typed by
//         the parameter (",ii" / ",if"). Only unbounded text (inputName, the
//         mute list) is still ",is".
//       - /remoteInput/arrayAtten1..10 ",if" (channel, dB -60..0): an input's
//         level to each output array, both ways - set and inc/dec from the
//         tablet, and in the full dump, the per-channel resync, the
//         selected-channel dump and the selected channel's echo.
//       - array mute (session state, never saved): tablet -> desktop
//         /arrayAdjust/mute ",ii" (array 1-10, 0/1), an absolute state beside
//         the /arrayAdjust/ deltas; desktop -> tablet /remote/array/mute
//         (count, then 0/1 per array) in the full dump, to every tablet after
//         any change (the sender included: it is the confirmation) and every
//         2 s. An older desktop counts /arrayAdjust/mute as a parse error.
//       - a /remote/channelList push that lists a channel new to the tablets, or
//         one whose mono/stereo type flipped, is followed by that channel's own
//         dump (the /remote/requestResync <number> answer), so a channel added
//         mid-session arrives whole — its stereo image included — rather than as
//         the name/position burst alone.
//       - /remote/channelList repeats every 2 s (the inventory the tablets should
//         hold; a full-replacement snapshot, so a no-op on a tablet that has
//         it), and the name/position/offset/cluster burst of an input-count
//         change goes as paced bundles instead of one datagram per message.
//       - tablet map (Network/RemoteMapGeometry.h): the speakers and the shapes
//         drawn on the desktop Map, origin-relative metres, read-only on the
//         tablet. /remote/map/speakers ",iiii" rev chunk chunkCount total + n x
//         "iifff" (number, array, x, y, orientation deg; visible ones only, at
//         most 32 per chunk); /remote/map/shapes ",ii" rev count; one or more
//         /remote/map/shape ",iiiiiiifffs" rev index part partCount closed
//         colourARGB dashed lineWidth labelX labelY label + k x "ff" (flattened
//         outline, <= 80 points per part, label in part 0). Sent in the full
//         dump, on change (coalesced 150 ms) and on request; /remote/map/rev
//         ",ii" (speakersRev, shapesRev) repeats every 2 s, and a tablet
//         holding another revision asks with /remote/map/request ",i" mask
//         (1 speakers, 2 shapes), answered to it alone, at most every 250 ms.
//       - a main and a backup processor (Network/Pair/): /remote/pair ",ssiis"
//         role ("main" | "backup"), state ("alone" | "leading" | "following" |
//         "waiting" | "bothSending"), linked (0/1), in step (1, 0, -1 not
//         known), alarm (one sentence, empty when nothing). Sent by each
//         processor of a pair after every /remote/ping and /remote/heartbeat
//         and when any of it changes; a processor with no role never sends it.
//         The one that follows or waits keeps the handshake with each tablet
//         and sends nothing else: no dump, no visualisation, no echo. A tablet
//         set for two processors shows the one whose state is alone, leading
//         or bothSending, and is dumped to by the one that takes over.
constexpr int kRemoteProtocolVersion = 4;

} // namespace WFSNetwork
