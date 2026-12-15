function onTestChimera() {
	callDBus("bedrock.chimera", "/persistent", "bedrock.chimera.scripting", "return", "");
}

function onTestChimera2() {
	callDBus("bedrock.chimera", "/persistent", "bedrock.chimera.scripting", "end", "");
}

let success1 = registerShortcut("Title", "Test Chimera", "Microphone Mute", onTestChimera);
let success2 = registerShortcut("Title2", "Test Chimera2", "Ins", onTestChimera2);

console.log("Persistent script loaded:", success1, success2);
