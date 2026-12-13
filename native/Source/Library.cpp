#include "Plugin.h"
#include "Library.h"
#include <numeric>

MachineDNAProcessor::~MachineDNAProcessor() {
    kitCancel.store(true);
    libraryJobs.removeAllJobs(true, -1); // The worker never outlives processor/sample ownership.
}

void MachineDNAProcessor::startFolder(const juce::File& folder, bool random) {
    if (kitBusy.exchange(true)) return;
    kitCancel.store(false);
    uint32_t selectionSeed;
    {
        juce::ScopedLock lock(sampleLock);
        kitFolder=folder;kitRandom=random;
        selectionSeed=uint32_t(gv[Seed]->load())+kitGeneration++*7919u;
        status="Ordner wird durchsucht …";
    }
    libraryJobs.addJob([this,folder,random,selectionSeed]{ fillFolder(folder,random,selectionSeed); });
}

int MachineDNAProcessor::fillFolder(const juce::File& folder, bool random, uint32_t seed) {
    kitBusy.store(true);
    struct Finish { std::atomic<bool>& flag; ~Finish(){flag.store(false);} } finish{kitBusy};
    auto tell=[&](juce::String message){juce::ScopedLock lock(sampleLock);status=message;};
    auto cancelled=[&]{return kitCancel.load();};
    if(!folder.isDirectory()){tell("Kein lesbarer Ordner. Bitte einen Sample-Ordner wählen.");return 0;}
    struct Candidate{juce::File file;int voice;};
    std::vector<Candidate> files;
    int visited=0,loops=0;bool limited=false;
    for (const auto& entry:juce::RangedDirectoryIterator(folder,true,"*",juce::File::findFiles,juce::File::FollowSymlinks::no)) {
        if(cancelled()){tell("Ordnersuche abgebrochen. Bereits geladene Pads bleiben erhalten.");return 0;}
        if(++visited>200000){limited=true;break;}
        const auto file=entry.getFile();
        if(!file.hasFileExtension("wav;aif;aiff;flac;ogg;mp3"))continue;
        const auto relative=folder.getFileName()+"/"+file.getRelativePathFrom(folder);
        if(md::isLoop(relative)){++loops;continue;}
        if(file.getSize()<44||file.getSize()>20*1024*1024)continue;
        const int voice=md::classify(relative);
        if(random||voice>=0)files.push_back({file,voice});
        if(files.size()>=50000){limited=true;break;}
        if(visited%512==0)tell("Suche … "+juce::String(files.size())+" passende Dateien");
    }
    std::sort(files.begin(),files.end(),[](auto&a,auto&b){return a.file.getFullPathName().compareNatural(b.file.getFullPathName())<0;});
    std::mt19937 rng(seed);std::shuffle(files.begin(),files.end(),rng);
    std::vector<bool> used(files.size());int loaded=0,failed=0;juce::StringArray missing;
    for(int pad=0;pad<16&&!cancelled();++pad){
        bool success=false;int attempts=0;
        for(size_t i=0;i<files.size()&&!cancelled();++i){
            if(used[i]||(!random&&files[i].voice!=pad%8))continue;
            used[i]=true;
            if(loadSample(pad,files[i].file)){success=true;++loaded;break;}
            ++failed;if(++attempts>=64)break;
        }
        if(!success)missing.addIfNotAlreadyThere(md::voiceLabel(pad%8));
    }
    juce::String message=juce::String(loaded)+"/16 Pads geladen · "+juce::String(files.size())+" Kandidaten";
    if(cancelled())message+=" · abgebrochen";
    if(!missing.isEmpty())message+=" · unverändert: "+missing.joinIntoString(", ");
    if(loops)message+=" · "+juce::String(loops)+" Loop-Dateien ausgelassen";
    if(failed)message+=" · "+juce::String(failed)+" Dateien nicht lesbar";
    if(limited)message+=" · Suchlimit erreicht; kleineren Unterordner wählen";
    tell(message);return loaded;
}
