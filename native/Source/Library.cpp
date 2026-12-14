#include "Plugin.h"
#include "Library.h"
#include <numeric>

MachineDNAProcessor::~MachineDNAProcessor() {
    kitCancel.store(true);
    libraryJobs.removeAllJobs(true, -1); // The worker never outlives processor/sample ownership.
}

void MachineDNAProcessor::startFolder(const juce::File& folder, bool random, bool refresh,int target) {
    if (kitBusy.exchange(true)) return;
    kitCancel.store(false);
    uint32_t selectionSeed;
    {
        juce::ScopedLock lock(sampleLock);
        kitFolder=folder;kitRandom=random;
        selectionSeed=uint32_t(gv[Seed]->load())+kitGeneration++*7919u;
        status="Ordner wird durchsucht …";
    }
    libraryJobs.addJob([this,folder,random,selectionSeed,refresh,target]{ if(refresh)drawFiles.clear();fillFolder(folder,random,selectionSeed,DVD_SINGLE||target>=0,std::max(0,target)); });
}

int MachineDNAProcessor::fillFolder(const juce::File& folder, bool random, uint32_t seed, bool single,int target) {
    kitBusy.store(true);
    struct Finish { std::atomic<bool>& flag; ~Finish(){flag.store(false);} } finish{kitBusy};
    auto tell=[&](juce::String message){juce::ScopedLock lock(sampleLock);status=message;};
    auto cancelled=[&]{return kitCancel.load();};
    if(!folder.isDirectory()){tell("Kein lesbarer Ordner. Bitte einen Sample-Ordner wählen.");return 0;}
    auto drawOne=[&](){
        std::mt19937 gen(seed);
        const size_t count=drawFiles.size();
        // Partial shuffle on the worker. Previously played file is a fallback only.
        const auto previous=std::find(drawFiles.begin(),drawFiles.end(),lastDraw);
        size_t remaining=count;
        if(previous!=drawFiles.end())std::iter_swap(previous,drawFiles.begin()+--remaining);
        for(size_t attempt=0;attempt<std::min<size_t>(64,count)&&!cancelled();++attempt){
            size_t index=count-1;
            if(remaining){
                auto next=std::uniform_int_distribution<size_t>(0,remaining-1)(gen);
                index=--remaining;
                std::swap(drawFiles[next],drawFiles[index]);
            }
            if(loadSample(target,drawFiles[index])){
                lastDraw=drawFiles[index];
                tell(lastDraw.getFileName()+" / "+juce::String(count)+" samples");
                return 1;
            }
        }
        if(!cancelled())drawFiles.clear();
        tell(cancelled()?"Suche abgebrochen":"Kein lesbares Sample gefunden. Klang bleibt erhalten.");
        return 0;
    };
    if(single&&folder==drawRoot&&!drawFiles.empty())return drawOne();
    struct Candidate{juce::File file;int voice;};
    std::vector<Candidate> files;
    int visited=0,loops=0;bool limited=false;
    for (const auto& entry:juce::RangedDirectoryIterator(folder,true,"*",juce::File::findFiles,juce::File::FollowSymlinks::no)) {
        if(cancelled()){tell("Ordnersuche abgebrochen. Bereits geladene Pads bleiben erhalten.");return 0;}
        if(++visited>200000){limited=true;break;}
        const auto file=entry.getFile();
        if(!file.hasFileExtension("wav;aif;aiff;flac;ogg;mp3"))continue;
        const auto relative=folder.getFileName()+"/"+file.getRelativePathFrom(folder);
        if(!single&&md::isLoop(relative)){++loops;continue;}
        if(file.getSize()<44||file.getSize()>20*1024*1024)continue;
        const int voice=md::classify(relative);
        if(single||random||voice>=0)files.push_back({file,voice});
        if(files.size()>=50000){limited=true;break;}
        if(visited%512==0)tell("Suche … "+juce::String(files.size())+" passende Dateien");
    }
    std::sort(files.begin(),files.end(),[](auto&a,auto&b){return a.file.getFullPathName().compareNatural(b.file.getFullPathName())<0;});
    std::mt19937 rng(seed);std::shuffle(files.begin(),files.end(),rng);
    if(single){
        drawRoot=folder;drawFiles.clear();
        for(auto& c:files)drawFiles.push_back(c.file);
        return drawOne();
    }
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
