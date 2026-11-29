# libSceNKWebKit

## add Unknown function info

- [ISO WebVTT cue parsing](../../../core/libs/prx/libSceNKWebKit/src/IsoVttCueParsing.cpp) uses the DataView and box reader from #22480 and the five String fields of the [legacy cue](https://github.com/WebKit/WebKit/blob/c55364d53f971f63a709976f168d932d558b8909/Source/WebCore/platform/graphics/iso/ISOVTTCue.cpp). A UUID child inherits the base reader's unsupported extended-type conversion. Closes when: compared with a console module including extended-type children and resizable views.

## remove `_ZN7WebCore12ISOWebVTTCue5parseERN3JSC8DataViewERj`
