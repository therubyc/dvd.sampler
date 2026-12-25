#include "Plugin.h"
#include <juce_gui_extra/juce_gui_extra.h>
#include "BinaryData.h"
class MachineDNAEditor final:public juce::AudioProcessorEditor,private juce::Timer {
 struct Browser final:juce::WebBrowserComponent {
  Browser(const Options&o):WebBrowserComponent(o){}
  bool pageAboutToLoad(const juce::String&url)override{return url=="about:blank"||url.startsWith(getResourceProviderRoot());}
 };
 MachineDNAProcessor&processor;std::unique_ptr<Browser>browser;juce::Label fallback;bool ready=false;int settle=0;
public:
 MachineDNAEditor(MachineDNAProcessor&p):AudioProcessorEditor(p),processor(p){setResizable(true,true);setResizeLimits(850,700,1600,1400);setSize(1200,900);
 auto options=juce::WebBrowserComponent::Options{}.withNativeIntegrationEnabled()
#if JUCE_WINDOWS
  .withBackend(juce::WebBrowserComponent::Options::Backend::webview2).withWinWebView2Options(juce::WebBrowserComponent::Options::WinWebView2{}.withUserDataFolder(juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("MachineDNA-WebView2")).withStatusBarDisabled())
#endif
  .withResourceProvider([](const juce::String&path)->std::optional<juce::WebBrowserComponent::Resource>{if(path=="/"||path=="/index.html"){
 const int size=DVD_SINGLE?BinaryData::sampler_htmlSize:BinaryData::machine_htmlSize;
 const char* src=DVD_SINGLE?BinaryData::sampler_html:BinaryData::machine_html;
 std::vector<std::byte> bytes(size);std::memcpy(bytes.data(),src,size);
 return juce::WebBrowserComponent::Resource{std::move(bytes),"text/html"};}
 if(path=="/advanced"){std::vector<std::byte>data(static_cast<size_t>(BinaryData::index_htmlSize));std::memcpy(data.data(),BinaryData::index_html,size_t(BinaryData::index_htmlSize));return juce::WebBrowserComponent::Resource{std::move(data),"text/html"};}return std::nullopt;}).withEventListener("mdCommand",[this](juce::var data){ready=true;
 if(data["type"].toString()=="dragPrint"){
   auto file=processor.makeDragFile();
   if(file.existsAsFile())juce::DragAndDropContainer::performExternalDragDropOfFiles({file.getFullPathName()},false,this);
 }else processor.command(data);});
 if(juce::WebBrowserComponent::areOptionsSupported(options)){browser=std::make_unique<Browser>(options);addAndMakeVisible(*browser);browser->goToURL(juce::WebBrowserComponent::getResourceProviderRoot());}else{fallback.setText("Editor nicht verfuegbar (Windows: Microsoft Edge WebView2 Runtime fehlt).\nAudio und MIDI funktionieren auch ohne Editor.",juce::dontSendNotification);fallback.setJustificationType(juce::Justification::centred);addAndMakeVisible(fallback);}resized();startTimerHz(8);
 }
 ~MachineDNAEditor()override{processor.preview.store(false);processor.enqueue({12,0,0});for(int i=0;i<(DVD_SINGLE?1:16);++i)if(processor.engine.motion[i].writing.load())processor.enqueue({5,i,0});}
 void resized()override{if(browser)browser->setBounds(getLocalBounds());fallback.setBounds(getLocalBounds());}
 void timerCallback()override{if(browser&&ready&&isShowing()&&settle<6){
   ++settle;
   if(settle==1||settle==4){browser->setBounds(getLocalBounds().withTrimmedRight(1));resized();}
 }
 if(browser&&ready)browser->emitEventIfBrowserIsVisible("mdState",processor.snapshot());}
};
juce::AudioProcessorEditor*MachineDNAProcessor::createEditor(){return new MachineDNAEditor(*this);}
