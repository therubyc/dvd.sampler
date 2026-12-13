#include "Plugin.h"
#include <juce_gui_extra/juce_gui_extra.h>
#include "BinaryData.h"
class MachineDNAEditor final:public juce::AudioProcessorEditor,private juce::Timer {
 struct Browser final:juce::WebBrowserComponent {
  Browser(const Options&o):WebBrowserComponent(o){}
  bool pageAboutToLoad(const juce::String&url)override{return url=="about:blank"||url.startsWith(getResourceProviderRoot());}
 };
 MachineDNAProcessor&processor;std::unique_ptr<Browser>browser;juce::Label fallback;bool ready=false;
public:
 MachineDNAEditor(MachineDNAProcessor&p):AudioProcessorEditor(p),processor(p){setResizable(true,true);setResizeLimits(850,700,1600,1400);setSize(1240,1000);
 auto options=juce::WebBrowserComponent::Options{}.withBackend(juce::WebBrowserComponent::Options::Backend::webview2).withNativeIntegrationEnabled().withWinWebView2Options(juce::WebBrowserComponent::Options::WinWebView2{}.withUserDataFolder(juce::File::getSpecialLocation(juce::File::tempDirectory).getChildFile("MachineDNA-WebView2")).withStatusBarDisabled()).withResourceProvider([](const juce::String&path)->std::optional<juce::WebBrowserComponent::Resource>{if(path=="/"||path=="/index.html"){std::vector<std::byte>data(static_cast<size_t>(BinaryData::index_htmlSize));std::memcpy(data.data(),BinaryData::index_html,size_t(BinaryData::index_htmlSize));return juce::WebBrowserComponent::Resource{std::move(data),"text/html"};}return std::nullopt;}).withEventListener("mdCommand",[this](juce::var data){ready=true;processor.command(data);});
 if(juce::WebBrowserComponent::areOptionsSupported(options)){browser=std::make_unique<Browser>(options);addAndMakeVisible(*browser);browser->goToURL(juce::WebBrowserComponent::getResourceProviderRoot());}else{fallback.setText("Machine DNA: Microsoft Edge WebView2 Runtime fehlt.\nAudio und MIDI funktionieren auch ohne Editor.",juce::dontSendNotification);fallback.setJustificationType(juce::Justification::centred);addAndMakeVisible(fallback);}resized();startTimerHz(8);
 }
 void resized()override{if(browser)browser->setBounds(getLocalBounds());fallback.setBounds(getLocalBounds());}
 void timerCallback()override{if(browser&&ready)browser->emitEventIfBrowserIsVisible("mdState",processor.snapshot());}
};
juce::AudioProcessorEditor*MachineDNAProcessor::createEditor(){return new MachineDNAEditor(*this);}
