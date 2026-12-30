// SPDX-License-Identifier: AGPL-3.0-or-later
// Leaving Final Fantasy XIII's PC version. FF13NovaFix loads this library from its addons folder.
//
// Alt+F4 closes the game without its "Are you sure you wish to exit the game?" question, the Escape
// key, which asks the same, does nothing, and the title menu gets a fourth row, QUIT GAME.
//
// Alt+F4 and the window's close button reach the game as WM_SYSCOMMAND with SC_CLOSE, which it
// hands to DefWindowProcA. A yes or no question asked while that call runs is answered yes. Escape
// is taken out of the messages the game fetches with PeekMessageA, so message boxes, which fetch
// their own, still close on it.
//
// The title menu is built with four rows. The game hides the last one, whose text is $title_special
// and which opens a screen named #TitleSp. Three places in the game's code are changed in memory:
// the check that hides the row, the name of its text, and what choosing it does. They are written
// only when all three hold the bytes of the Steam version this was made for, and only once the game
// fetches messages, since its code is still encrypted when libraries load.

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#define API __stdcall

__declspec(dllimport) void *API GetModuleHandleA(const char *name);
__declspec(dllimport) int API VirtualProtect(void *at, u32 size, u32 protect, u32 *old);
__declspec(dllimport) int API DisableThreadLibraryCalls(void *module);
__declspec(dllimport) int API FlushInstructionCache(void *process, const void *at, u32 size);
__declspec(dllimport) void *API GetCurrentProcess(void);
__declspec(dllimport) int API PostMessageA(void *window, u32 message, u32 what, u32 where);

enum { WM_NULL = 0, WM_KEYFIRST = 0x100, WM_SYSCHAR = 0x106, VK_ESCAPE = 0x1B };
enum { WM_SYSCOMMAND = 0x112, SC_CLOSE = 0xF060, MB_TYPEMASK = 0xF, MB_YESNO = 4, IDYES = 6 };
enum { PAGE_READWRITE = 4, PAGE_EXECUTE_READWRITE = 0x40 };

typedef int(API *Message)(void *, const void *, const void *, u32);
typedef int(API *Default)(void *, u32, u32, u32);
typedef struct { void *window; u32 message, what, where, time; int x, y; } Fetched;
typedef int(API *Fetch)(Fetched *, void *, u32, u32, u32);

static Message ask_wide, ask_narrow;
static Default handle;
static Fetch fetch;
static void *window;
static int closing, menu_done;

static int API on_ask_wide(void *w, const void *text, const void *title, u32 type) {
	return closing && (type & MB_TYPEMASK) == MB_YESNO ? IDYES : ask_wide(w, text, title, type);
}

static int API on_ask_narrow(void *w, const void *text, const void *title, u32 type) {
	return closing && (type & MB_TYPEMASK) == MB_YESNO ? IDYES : ask_narrow(w, text, title, type);
}

static int API on_handle(void *w, u32 message, u32 what, u32 where) {
	int close = message == WM_SYSCOMMAND && (what & 0xFFF0) == SC_CLOSE;
	window = w;
	closing += close;
	int result = handle(w, message, what, where);
	closing -= close;
	return result;
}

static int row_shown(void) { return 1; }

static void quit(void) {
	if (window) PostMessageA(window, WM_SYSCOMMAND, SC_CLOSE, 0);
}

static void put(void *place, const void *bytes, u32 size, u32 protect) {
	u32 old;
	if (!VirtualProtect(place, size, protect, &old)) return;
	for (u32 i = 0; i < size; i++) ((volatile u8 *)place)[i] = ((const u8 *)bytes)[i];
	VirtualProtect(place, size, old, &old);
	FlushInstructionCache(GetCurrentProcess(), place, size);
}

static int holds(const u8 *place, const u8 *bytes, u32 size) {
	for (u32 i = 0; i < size; i++)
		if (place[i] != bytes[i]) return 0;
	return 1;
}

static void call_to(u8 *code, const u8 *place, void (*function)(void)) {
	u32 distance = (u32)function - ((u32)place + 5);
	code[0] = 0xE8;
	for (int i = 0; i < 4; i++) code[1 + i] = (u8)(distance >> (8 * i));
}

static void add_menu_row(u8 *game) {
	static const char label[] = "QUIT GAME";
	// test the game's mode; hide the row when the answer is 0
	static const u8 hides[] = {0xE8, 0xD5, 0xE6, 0x9E, 0xFF, 0x85, 0xC0, 0x75, 0x21};
	// push "$title_special"; lea ecx, [ebp-0x10]; call
	static const u8 names[] = {0x68, 0x8C, 0x9B, 0x19, 0x01, 0x8D, 0x4D, 0xF0, 0xE8, 0x3A, 0xA8, 0xED, 0xFF};
	// open #TitleSp unless the game's mode is 4; the jump at the end skips to after that code
	static const u8 opens[] = {0x8B, 0x15, 0xBC, 0xC9, 0x81, 0x02, 0x89, 0x55, 0xC8, 0x8B, 0x45, 0xC8, 0x8B, 0x88,
	                           0x38, 0x03, 0x00, 0x00, 0x89, 0x4D, 0xC4, 0x83, 0x7D, 0xC4, 0x04, 0x74, 0x66};
	u8 *hide = game + 0x6212C6, *name = game + 0x622029, *open = game + 0x624F54, code[7];
	const u8 *header = game + *(u32 *)(game + 0x3C);
	if (game != (u8 *)0x400000 || *(u32 *)(header + 0x50) < 0x625000) return;
	if (!holds(hide, hides, sizeof hides) || !holds(name, names, sizeof names) || !holds(open, opens, sizeof opens)) return;
	const char *text = label;
	put(name + 1, &text, 4, PAGE_EXECUTE_READWRITE);
	call_to(code, open, quit);
	code[5] = 0xEB;
	code[6] = sizeof opens + 0x66 - 7;
	put(open, code, 7, PAGE_EXECUTE_READWRITE);
	call_to(code, hide, (void (*)(void))row_shown);
	put(hide, code, 5, PAGE_EXECUTE_READWRITE);
}

static int API on_fetch(Fetched *m, void *w, u32 first, u32 last, u32 how) {
	if (!menu_done) {
		menu_done = 1;
		add_menu_row(GetModuleHandleA(0));
	}
	int any = fetch(m, w, first, last, how);
	if (any && m->message >= WM_KEYFIRST && m->message <= WM_SYSCHAR && m->what == VK_ESCAPE) m->message = WM_NULL;
	return any;
}

static int same(const char *a, const char *b, int fold) {
	for (;; a++, b++) {
		char x = *a, y = *b;
		if (fold && x >= 'A' && x <= 'Z') x += 32;
		if (x != y) return 0;
		if (!x) return 1;
	}
}

// The place in the game's import table that holds the address of one function of user32.dll.
static void **imported(u8 *game, const char *name) {
	u8 *header = game + *(u32 *)(game + 0x3C);
	u32 table = *(u32 *)(header + 0x80);
	if (*(u16 *)game != 0x5A4D || *(u32 *)header != 0x4550 || !table) return 0;
	for (u32 *library = (u32 *)(game + table); library[3]; library += 5) {
		if (!library[0] || !same((char *)game + library[3], "user32.dll", 1)) continue;
		u32 *names = (u32 *)(game + library[0]);
		void **places = (void **)(game + library[4]);
		for (; *names; names++, places++)
			if (!(*names >> 31) && same((char *)game + *names + 2, name, 0)) return places;
	}
	return 0;
}

static void replace(void **place, void *function) { put(place, &function, sizeof function, PAGE_READWRITE); }

int API DllMain(void *module, u32 reason, void *reserved) {
	(void)reserved;
	if (reason != 1) return 1;
	DisableThreadLibraryCalls(module);
	u8 *game = GetModuleHandleA(0);
	void **wide = imported(game, "MessageBoxW"), **narrow = imported(game, "MessageBoxA");
	void **def = imported(game, "DefWindowProcA"), **peek = imported(game, "PeekMessageA");
	if (!wide || !narrow || !def || !peek) return 0;
	ask_wide = (Message)*wide;
	ask_narrow = (Message)*narrow;
	handle = (Default)*def;
	fetch = (Fetch)*peek;
	replace(wide, on_ask_wide);
	replace(narrow, on_ask_narrow);
	replace(def, on_handle);
	replace(peek, on_fetch);
	return 1;
}
