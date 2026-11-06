function getMainWindowAt(point) {
	const windows = workspace.windowAt(point, -1);

	for (let i = 0; i < windows.length; i++) {
		const window = windows[i];
		if (window.normalWindow && window.resourceClass !== "") return window;
	}

	return undefined;
}

const cursorPos = workspace.cursorPos;
const window = getMainWindowAt(cursorPos);

const bounds = {
	x: window?.x ?? 0,
	y: window?.y ?? 0,
	width: window?.width ?? workspace.activeScreen.geometry.width,
	height: window?.height ?? workspace.activeScreen.geometry.height,
	cursorX: cursorPos.x,
	cursorY: cursorPos.y
};

callDBus("bedrock.chimera", "/query", "bedrock.chimera.scripting", "return", JSON.stringify(bounds));
