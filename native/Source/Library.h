#pragma once
#include <juce_core/juce_core.h>
#include <algorithm>
#include <random>

namespace md {
// Name matching is deliberately conservative: no audio recognition is claimed.
inline juce::String words(juce::String text) {
    text = text.toLowerCase();
    juce::String result;
    for (auto c : text) result += (c >= 'a' && c <= 'z') ? juce::String::charToString(c) : " ";
    return " " + juce::StringArray::fromTokens(result, " ", "").joinIntoString(" ") + " ";
}
inline bool has(const juce::String& text, std::initializer_list<const char*> names) {
    for (auto name : names) if (text.contains(" " + juce::String(name) + " ")) return true;
    return false;
}
inline bool isLoop(const juce::String& path) {
    return has(words(path), {"loop", "loops", "groove", "grooves", "beat", "beats", "break", "breaks"});
}
inline int voiceName(const juce::String& text) {
    const auto w = words(text);
    auto compact = w.removeCharacters(" ");
    if (has(w,{"oh","ohh","openhat","openhats"}) || compact.contains("openhihat") || compact.contains("hihatopen") || (has(w,{"open"}) && has(w,{"hat","hats","hh","hihat"}))) return 3;
    if (has(w,{"ch","chh","closedhat","closedhats"}) || compact.contains("closedhihat") || compact.contains("hihatclosed") || (has(w,{"closed"}) && has(w,{"hat","hats","hh","hihat"}))) return 2;
    if (has(w,{"bd","kick","kicks","kickdrum","bassdrum"}) || (has(w,{"bass"})&&has(w,{"drum","drums"}))) return 0;
    if (has(w,{"sd","snare","snares","snaredrum"})) return 1;
    if (has(w,{"cp","clp","clap","claps","handclap","handclaps"})) return 4;
    if (has(w,{"tom","toms","lt","mt","ht","lowtom","midtom","hitom","hightom"})) return 5;
    if (has(w,{"perc","percs","percussion","rim","rimshot","rimshots","rs","cb","cow","cowbell","conga","congas","clave","claves","shaker","shakers","tamb","tambourine","bongo","bongos","cab","cabasa","wood","woodblock","click","clicks"})) return 6;
    if (has(w,{"fx","sfx","effect","effects","crash","ride","cymbal","cymbals","noise","china","splash"})) return 7;
    if (has(w,{"hh","hat","hats","hihat","hihats","hhc"})) return 2; // Unspecified hats -> closed only.
    return -1;
}
inline int classify(const juce::String& relativePath) {
    if (isLoop(relativePath)) return -1;
    auto normal = relativePath.replaceCharacter('\\','/');
    int category = voiceName(normal.fromLastOccurrenceOf("/", false, false).upToLastOccurrenceOf(".",false,false));
    if (category >= 0) return category;
    // Generic names like 001.wav may inherit a category from their parent folder.
    if (has(words(normal.fromLastOccurrenceOf("/",false,false)),{"bass","synth","chord","pad","vocal"})) return -1;
    auto parents=normal.upToLastOccurrenceOf("/",false,false);
    while(parents.isNotEmpty()) {
        const auto leaf=parents.fromLastOccurrenceOf("/",false,false);
        category=voiceName(leaf);
        if(category>=0)return category;
        if(!parents.contains("/"))break;
        parents=parents.upToLastOccurrenceOf("/",false,false);
    }
    return -1;
}
inline const char* voiceLabel(int id) {
    static const char* labels[] = {"BD","SD","CH","OH","CP","TOM","PERC","FX/CYM"};
    return labels[std::clamp(id,0,7)];
}
}
