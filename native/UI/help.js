// Delegated help also covers dynamically rebuilt pad, preset and variation buttons.
;(()=>{
 const advanced=!!document.querySelector('#fill-folder');
 const extra={audition:'Gewähltes Pad vorhören.',bpm:'Tempo des internen Sequenzers.',swing:'Jeden zweiten Schritt nach hinten verschieben.',seed:'Startwert der Zufallsfolge. Reset startet diese erneut.',clear:'Nur die Steps des aktuellen Pads löschen.',reset:'Memory und Zufallsfolge auf den Startwert zurücksetzen.',play:'Internes Pattern starten oder anhalten.',panic:'Alle Stimmen und den Sequenzer stoppen.',living:'DNA und stärkere Variation für alle Pads setzen.',mute:'Aktuelles Pad stummschalten.',folder:'Quellordner auswählen. Erst Fill 16 lädt ein Kit.',perhit:'Character bei jedem Treffer neu variieren.','fill-mode':'Padnamen abgleichen oder Dateien zufällig ziehen.','fill-folder':'Kit aus dem gewählten Ordner ersetzen.','cancel-folder':'Ordnersuche abbrechen.','color-mode':'Farbe der gemeinsamen Ausgangsstufe.','host-sync':'Pattern an Hostposition und Tempo koppeln.','dna-on':'Spielabhängige Variation aktivieren.','mutation-on':'Character-Kette dieser Stimme aktivieren.','guide-apply':'Aktuelle Auswahl übernehmen.',wave:'Übersicht des geladenen Samples.'};
 const help={
 strength:'Abstand der nächsten Generation zum Ausgangsklang.',unlock:'Alle gesperrten Parameter freigeben.',newSet:'Neue Varianten erzeugen. Sterne schützen einzelne Felder.',original:'Zum Vergleich die ursprüngliche Stimme anhören.', 
 load:'Eine Audiodatei auf die gewählte Stimme laden. Alternativ Datei direkt aufs Pad ziehen.',choose:'Quellordner auswählen. Die aktuellen Sounds bleiben erhalten.',draw:'Nur den gewählten Sound durch ein zufälliges Sample aus dem Ordner ersetzen.',match:'Für Fill 16 nach Instrumentennamen suchen oder zufällig auswählen.',fillKit:'Alle 16 Pads aus dem Ordner neu belegen. Vorhandene Sounds können ersetzt werden.',cancelKit:'Die Suche stoppen. Bereits geladene Sounds bleiben.',
 down:'Einen Halbton tiefer stimmen.',up:'Einen Halbton höher stimmen.',zero:'Stimmung auf den Grundton zurücksetzen.',pitch:'Grundton dieser Stimme um bis zu zwei Oktaven verschieben. Wirkt beim nächsten Anschlag.',stop:'Alle Stimmen und den internen Sequenzer stoppen.',midi:'Erweiterter Editor für Pattern, Seed und Master-Farbe.',strike13:'Diese Stimme mit den aktuellen Einstellungen anspielen.',
 play:'Ausschnitt einmal auslösen. Leertaste funktioniert ebenfalls.',wave:'Ausschnitt oder Slice-Marker ziehen. Doppelklick fügt einen Schnitt hinzu oder entfernt ihn.',reverse:'Ab dem nächsten Anschlag rückwärts spielen.',method:'An Transienten oder in gleich große Abschnitte schneiden.',equal:'Anzahl gleich langer Slices.',threshold:'Empfindlichkeit der Transientenerkennung.',reset:'Wiedergabebereich oder Schnittpunkte zurücksetzen.',vintage:'Zusätzliche 12-Bit-Wandlung vor der gewählten Sample-Maschine. Hi-Fi lässt sie aus.',
 syncLength:'Host-Takte ab der nächsten Taktgrenze aufnehmen. Free wartet auf Ton. Maximal 10 Sekunden.',armPrint:'Aufnahme des Masters starten oder beenden. New verwirft den letzten Take.',printWave:'Pegelverlauf der letzten Master-Aufnahme.',loadPrint:'Aktuelles Sample durch die Aufnahme ersetzen.',savePrint:'Master-Take als 24-Bit-Mono-WAV speichern.',dragPrint:'Die aufgenommene WAV in eine Spur oder einen Ordner ziehen.',
 per:'Character bei jedem Treffer leicht variieren.',dnaSwitch:'Spielabhängige Variation dieser Stimme ein- oder ausschalten.',bypass:'Die drei Character-Effekte gemeinsam umgehen.',xy:'Ziehen moduliert die Stimme. Auto speichert die Bewegung beim Loslassen.',expand:'Zwischen Play und der großen Motion-Ansicht wechseln.',rec:'Bei einer Bewegung automatisch aufnehmen. Wiedergabe erst durch Klick auf einen Take.',autoDial:'Beim Drehen eines Reglers eine Bewegung aufnehmen.',writeKnobs:'Alle 17 Regler und XY zusammen aufnehmen.',live:'Aufgezeichnete Bewegung stoppen und manuell regeln.',blend:'Zwischen vier gespeicherten Reglerzuständen über XY mischen.',storeCorner:'Anschließend A bis D zum Speichern anklicken.',
 source:'Fill oder eine Achse des Morph-Pads als Modulationsquelle wählen.',assign:'Auf einen Regler ziehen oder aktivieren und einen Regler bewegen.',every:'Alle wie viele Takte der Fill am Ende einsetzt.',span:'Dauer der Modulation vor dem Taktende.',shape:'Zeitlicher Verlauf der Modulation.',enable:'Periodische Fill-Modulation einschalten.',clear:'Alle Zuweisungen der aktuellen Quelle auf diesem Pad löschen.',test:'Gedrückt halten, um die maximale Fill-Wirkung vorzuhören.',curve:'Form und aktuelle Position der Fill-Modulation.',
 circuitOn:'Gemeinsame Elektronik für alle Stimmen aktivieren. Voice-Filter bleiben separat.',vel:'Anschlagstärke beim Vorhören.',velOn:'Vier anschlagabhängige Bereiche einschalten.',hear:'Aktuelle Velocity-Zone vorhören.',fx:'Zusätzlicher Effekt für die gewählte Velocity-Zone.',keep:'Diese Variation auf die Stimme übernehmen.',undoVar:'Letzte Übernahme zurücknehmen.',breed:'Aus der gewählten Variante eine neue Generation bilden.',back:'Vorschau verlassen und zu Play zurückkehren.',levelMeter:'Ausgangsspitze nach Master Gain.',loadMeter:'Momentane Belastung der virtuellen Stromversorgung.',heatMeter:'Aufgebaute Wärme der gemeinsamen Elektronik.'
 };
 const groups={pages:['Samples, Pads, Character und Resampling.','Maschine, Filter, ADSR, kurze Hits.','Morph aufnehmen, Szenen mischen und Fill zuweisen.','Gemeinsame Klangfarbe, Elektronik und Lautstärken.'],modes:['Ausschnitt als einzelnen Schlag spielen.','Sample in bis zu 16 Abschnitte schneiden.','Chromatisch spielen. Im Sampler ist MIDI 60 der Grundton.','Ausschnitt bis zum nächsten Trigger oder Stop wiederholen.'],view:['Wellenform und Schnittpunkte bearbeiten.','Klang und Länge abhängig vom Anschlag ändern.']};
 const knobs=['Abspielgeschwindigkeit und Tonhöhe zusammen verändern.','Dauer mit überlappenden Körnern dehnen.','Startpunkt innerhalb der Auswahl.','Untere Filtergrenze. Ganz links ohne Hochpass.','Abstand zur oberen Filtergrenze. Ganz rechts volle Breite.','Resonanz der 12-dB-Filter.','Stärke der DNA-Variation.','Wie lange vorherige Schläge nachwirken.','Streuung der Ausklangzeit. Die ADSR-Zeit liegt in Voice.','Akzent bei hohem Anschlag.','Langsame, zusammenhängende Verstimmung.'];
 const fxHelp=['Unbearbeitet','Schwankendes Lesetempo','Kurzer wiederholter Ausschnitt','Schneller Tonhöhenabfall','Anschlag verstärken','Bit- und Taktraster reduzieren','Phase des Lesekopfs modulieren','Ringmodulation','Rückwärts lesen','Kurze verzögerte Kopie','Gedämpfte Wiederholungen','Weich sättigen','Wellenform falten','Lesekopf zurückziehen','Abfallende Ringfrequenz','Puffer vor und zurück lesen','Abschnitte wiederholen','Pegel unregelmäßig absenken','Tempo auslaufen lassen','Verzögerte Kopie zumischen','Leise Quantisierungsreste','Zwischen Positionen springen','Vorgezogene Kopie','Fragmente umkehren','Gleichlaufschwankung','Zweite Tonlage','Rhythmische Sättigung','Bandstopp','12-Bit-Takt reduzieren'];
 const tip=document.createElement('aside');tip.id='help13';tip.hidden=true;
 tip.style.cssText='position:fixed;z-index:9999;max-width:320px;pointer-events:none;background:#142148;color:white;font:14px/1.45 Consolas;padding:9px 13px;border-radius:3px;white-space:normal;text-transform:none';
 document.body.append(tip);
 let tid,active;
 function hide(){clearTimeout(tid);active=null;tip.hidden=true}
 function describe(el){
   if(advanced&&extra[el.id])return extra[el.id];
   if(help[el.id])return help[el.id];
   let parent=el.parentElement;
   if(groups[parent.id])return groups[parent.id][Array.from(parent.children).indexOf(el)];
   if(parent.id==='xybox')return ['Sample rückwärts spielen.','Aktuellen Klang auslösen.','Automatische Aufnahme bei Berührung umschalten.','Stimmen und Sequenzer stoppen.'][Array.from(parent.children).indexOf(el)-1];
   if(el.closest('#takes'))return 'Take auswählen und starten. Leer wählt das Aufnahmeziel.';
   if(el.closest('#scenes'))return 'Mit Store Regler hier sichern. Blend mischt die vier Ecken.';
   if(el.closest('#bank'))return 'Stimme auswählen und spielen. Audiodatei hier ablegen, um dieses Pad zu ersetzen.';
   if(el.closest('#pads'))return 'Anschlagstärke, Slice oder Tonhöhe dieses Feldes anspielen.';
   if(el.closest('#locks'))return 'Diesen Parameter bei der nächsten Mutation festhalten oder freigeben.';
   if(el.closest('#variations'))return el.textContent.includes('★')||el.textContent.includes('☆')?'Favoriten in der nächsten Generation behalten.':'Variante vorhören. Erst Keep übernimmt die Werte.';
   if(el.closest('#slots')&&el.matches('select'))return fxHelp[el.selectedIndex]+' · Character-Modus wählen.';
   if(el.closest('#slots')&&el.matches('button'))return 'Diesen Character-Slot ein- oder ausschalten.';
   if(el.matches('.knob')&&typeof routes!=='undefined'){
     const n=routes.indexOf(el);
     return (knobs[n]||(n%2?'Effektcharakter einstellen.':'Anteil des Effekts im Signal.'))+' Alt + Ziehen für Modulation, Rechtsklick zum Entfernen.'
   }
   return el.title||el.closest('[title]')?.title||el.getAttribute('aria-label')||el.labels?.[0]?.innerText||el.closest('label')?.innerText||el.innerText?.trim()||el.id||'Wert ändern';
 }
 function point(e){
   const el=e.target.closest('button,input,select,meter,canvas,.knob,[role=button],[title],[draggable=true]');
   if(!el){hide();return}
   if(active===el)return;
   hide();active=el;
   tid=setTimeout(()=>{
     if(!el.isConnected)return;
     const r=el.getBoundingClientRect();tip.textContent=describe(el);tip.hidden=false;
     tip.style.left=Math.max(5,Math.min(innerWidth-tip.offsetWidth-8,r.left))+'px';
     tip.style.top=(r.bottom+tip.offsetHeight+12<innerHeight?r.bottom+7:Math.max(3,r.top-tip.offsetHeight-7))+'px'
   },520)
 }
 document.addEventListener('pointerover',point);document.addEventListener('focusin',point);
 for(const ev of ['pointerdown','keydown','focusout','wheel'])document.addEventListener(ev,hide,true);
 document.documentElement.addEventListener('mouseleave',hide);
})();
