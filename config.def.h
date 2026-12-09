/* Taken from https://github.com/djpohly/dwl/issues/466 */
#define COLOR(hex)    { ((hex >> 24) & 0xFF) / 255.0f, \
                        ((hex >> 16) & 0xFF) / 255.0f, \
                        ((hex >> 8) & 0xFF) / 255.0f, \
                        (hex & 0xFF) / 255.0f }
/* appearance */
static const int sloppyfocus               = 1;  /* focus follows mouse */
static const int bypass_surface_visibility = 0;  /* 1 means idle inhibitors will disable idle tracking even if it's surface isn't visible  */
static const int smartgaps                 = 0;  /* 1 means no outer gap when there is only one window */
static int gaps                            = 1;  /* 1 means gaps between windows are added */
static const unsigned int gappx            = 5; /* gap pixel between windows */
static const unsigned int borderpx         = 3;  /* border pixel of windows */
static const int showbar                   = 1;  /* 0 means no bar */
static const int topbar                    = 1;  /* 0 means bottom bar */
static const char *fonts[]                 = {"JetBrainsMono Nerd Font:size=12"};
static const float rootcolor[]             = COLOR(0x000000ff);
static const unsigned int snap             = 32; /* snap pixel */
static const float bordercolor[]           = COLOR(0x444444ff);
static const float focuscolor[]            = COLOR(0x005577ff);
static const float urgentcolor[]           = COLOR(0xff0000ff);
static const float fullscreen_bg[]         = {0.0f, 0.0f, 0.0f, 1.0f}; /* You can also use glsl colors */
static const uint32_t col_gray1            = 0x0E0E1EFF;
static const uint32_t col_gray2            = 0x45475AFF;
static const uint32_t col_gray3            = 0xEDF6FFFF;
static const uint32_t col_lavender         = 0xB4BEFEFF;
static uint32_t colors[][3]                = {
	/*               fg          bg          border    */
	[SchemeNorm] = { col_gray3,  col_gray1,  col_gray2 },
	[SchemeSel]  = { col_gray3,  col_gray2,  col_lavender },
	[SchemeUrg]  = { 0,          0,          0x770000ff },
};
/* rounded corners, shadows and blur, see scenefx */
static const int corner_radius             = 8;  /* radius of the corners of window contents, 0 disables them */
static const int corner_radius_only_floating = 0; /* 1 means only floating windows have rounded corners */
static const int shadow_sigma              = 20; /* blur sigma and size of window shadows, 0 disables them */
static const float shadow_color[]          = COLOR(0x00000080);
/* blur behind translucent windows. Set num_passes to 0 to disable it */
static const struct blur_data blur_data    = { .num_passes = 3, .radius = 5, .noise = 0.02f,
                                               .brightness = 0.9f, .contrast = 0.9f, .saturation = 1.1f };

/* tagging */
#define TAGCOUNT 5
static char *tags[TAGCOUNT] = { ".", ".", ".", ".", "." };

/* logging */
static int log_level = WLR_ERROR;

/* Browser executable, Wayland app ID, and commands. */
#define BROWSER "firefox"
#define BROWSER_APP_ID "firefox"
static const char preload_app_id[] = BROWSER_APP_ID;
static const char *const preloadcmd[] = { BROWSER, "--new-window", "about:blank", NULL };
static const char *const browser[] = { BROWSER, "--new-window", "about:newtab", NULL };

static const Rule rules[] = {
	/* app_id             title       tags mask     isfloating   monitor */
	//{ "Gimp_EXAMPLE",     NULL,       0,            1,           -1 }, /* Start on currently visible tags floating, not tiled */
	//{ "firefox_EXAMPLE",  NULL,       1 << 8,       0,           -1 }, /* Start on ONLY tag "9" */
    { BROWSER_APP_ID,     NULL,       1 << 1,       0,           -1 },
    { "zathura",          NULL,       1 << 2,       0,           -1 },
    { "pavucontrol",      NULL,         0,          1,           -1 },
    { "pcmanfm",          NULL,         0,          1,           -1 },
    { "lxappearance",     NULL,         0,          1,           -1 },
    { "ranger",           NULL,         0,          1,           -1 },
    { "yazi",             NULL,         0,          1,           -1 },
    { "wiremix",          NULL,         0,          1,           -1 },
    /* default/example rule: can be changed but cannot be eliminated; at least one rule must exist */
};

/* layout(s) */
static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[]=",      tile },
	{ "><>",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
};

/* monitors */
/* (x=-1, y=-1) is reserved as an "autoconfigure" monitor position indicator
 * WARNING: negative values other than (-1, -1) cause problems with Xwayland clients due to
 * https://gitlab.freedesktop.org/xorg/xserver/-/issues/899 */
static const MonitorRule monrules[] = {
   /* name        mfact  nmaster scale layout       rotate/reflect                x    y
    * example of a HiDPI laptop monitor:
    { "eDP-1",    0.5f,  1,      2,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 }, */
	{ NULL,       0.55f, 1,      1,    &layouts[0], WL_OUTPUT_TRANSFORM_NORMAL,   -1,  -1 },
	/* default monitor rule: can be changed but cannot be eliminated; at least one monitor rule must exist */
};

/* keyboard */
static const struct xkb_rule_names xkb_rules = {
	/* can specify fields: rules, model, layout, variant, options */
	/* example:
	.options = "ctrl:nocaps",
	*/
    .layout  = "hu",
	.options = "caps:escape",
};

static const int repeat_rate = 30;
static const int repeat_delay = 250;

/* Trackpad */
static const int tap_to_click = 1;
static const int tap_and_drag = 1;
static const int drag_lock = 1;
static const int natural_scrolling = 1;
static const int disable_while_typing = 1;
static const int left_handed = 0;
static const int middle_button_emulation = 0;
/* You can choose between:
LIBINPUT_CONFIG_SCROLL_NO_SCROLL
LIBINPUT_CONFIG_SCROLL_2FG
LIBINPUT_CONFIG_SCROLL_EDGE
LIBINPUT_CONFIG_SCROLL_ON_BUTTON_DOWN
*/
static const enum libinput_config_scroll_method scroll_method = LIBINPUT_CONFIG_SCROLL_2FG;

/* You can choose between:
LIBINPUT_CONFIG_CLICK_METHOD_NONE
LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS
LIBINPUT_CONFIG_CLICK_METHOD_CLICKFINGER
*/
static const enum libinput_config_click_method click_method = LIBINPUT_CONFIG_CLICK_METHOD_BUTTON_AREAS;

/* You can choose between:
LIBINPUT_CONFIG_SEND_EVENTS_ENABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED
LIBINPUT_CONFIG_SEND_EVENTS_DISABLED_ON_EXTERNAL_MOUSE
*/
static const uint32_t send_events_mode = LIBINPUT_CONFIG_SEND_EVENTS_ENABLED;

/* You can choose between:
LIBINPUT_CONFIG_ACCEL_PROFILE_FLAT
LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE
*/
static const enum libinput_config_accel_profile accel_profile = LIBINPUT_CONFIG_ACCEL_PROFILE_ADAPTIVE;
static const double accel_speed = 0.0;

/* You can choose between:
LIBINPUT_CONFIG_TAP_MAP_LRM -- 1/2/3 finger tap maps to left/right/middle
LIBINPUT_CONFIG_TAP_MAP_LMR -- 1/2/3 finger tap maps to left/middle/right
*/
static const enum libinput_config_tap_button_map button_map = LIBINPUT_CONFIG_TAP_MAP_LRM;

/* If you want to use the windows key for MODKEY, use WLR_MODIFIER_LOGO */
#define MODKEY WLR_MODIFIER_LOGO 

#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                    KEY,            view,            {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL,  KEY,            toggleview,      {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_SHIFT, KEY,            tag,             {.ui = 1 << TAG} }, \
	{ MODKEY|WLR_MODIFIER_CTRL|WLR_MODIFIER_SHIFT,KEY,toggletag,  {.ui = 1 << TAG} }

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

#define TERMINAL "footclient"

/* commands */
static const char *termcmd[]      = { TERMINAL, NULL };
static const char *menucmd[]      = { "fuzzel", NULL };
//static const char *file_manager[] = { TERMINAL, "-w", "850x600", "-a", "ranger", "-e", "ranger", NULL };
static const char *file_manager[] = { TERMINAL, "-w", "850x600", "-a", "yazi", "-o", "main.resize-by-cells=no", "-e", "yazi", NULL };
static const char *powermenu[]    = { "fuzzel-powermenu", NULL };
//static const char *network[]      = { "networkmanager_dmenu", "--config", "~/.config/networkmanager-dmenu/fuzzel.ini", NULL };
//static const char *bluetooth[]    = { "DMENU_BLUETOOTH_LAUNCHER='fuzzel --dmenu --minimal-lines'", "dmenu-bluetooth", NULL };
//static const char *passmenu[]     = { "passmenu", "-m", dmenumon, NULL };
static const char *screenshot[]   = { "fuzzel-screenshot", NULL };
static const char *todo[]         = { "fuzzel-todo", NULL };
static const char *vpn[]          = { "fuzzel-vpn", NULL };
//static const char *xrandr[]       = { "dmenu-xrandr", "-m", dmenumon, NULL };

static const Key keys[] = {
	/* modifier                  key                  function          argument */
	{ MODKEY,                    XKB_KEY_p,           spawn,            {.v = menucmd} },
	{ MODKEY,                    XKB_KEY_Return,      spawn,            {.v = termcmd} },
	//{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_s,           togglebar,        {0} },
	{ MODKEY,                    XKB_KEY_j,           focusstack,       {.i = +1} },
	{ MODKEY,                    XKB_KEY_k,           focusstack,       {.i = -1} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_j,           movestack,        {.i = +1} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_k,           movestack,        {.i = -1} },
	{ MODKEY,                    XKB_KEY_i,           incnmaster,       {.i = +1} },
	{ MODKEY,                    XKB_KEY_d,           incnmaster,       {.i = -1} },
	{ MODKEY,                    XKB_KEY_h,           setmfact,         {.f = -0.05f} },
	{ MODKEY,                    XKB_KEY_l,           setmfact,         {.f = +0.05f} },
	{ MODKEY,                    XKB_KEY_space,       zoom,             {0} },
	{ MODKEY,                    XKB_KEY_Tab,         view,             {0} },
	{ MODKEY,                    XKB_KEY_q,           killclient,       {0} },
	{ MODKEY,                    XKB_KEY_t,           setlayout,        {.v = &layouts[0]} },
	{ MODKEY,                    XKB_KEY_f,           setlayout,        {.v = &layouts[1]} },
	{ MODKEY,                    XKB_KEY_m,           setlayout,        {.v = &layouts[2]} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_space,       setlayout,        {0} },
	{ MODKEY,                    XKB_KEY_f,           togglefloating,   {0} },
	{ MODKEY,                    XKB_KEY_e,           togglefullscreen, {0} },
	{ MODKEY,                    XKB_KEY_0,           view,             {.ui = ~0} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_0,           tag,              {.ui = ~0} },
	{ MODKEY,                    XKB_KEY_g,           togglegaps,       {0} },
	{ MODKEY,                    XKB_KEY_comma,       focusmon,         {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY,                    XKB_KEY_period,      focusmon,         {.i = WLR_DIRECTION_RIGHT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_comma,       tagmon,           {.i = WLR_DIRECTION_LEFT} },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_period,      tagmon,           {.i = WLR_DIRECTION_RIGHT} },
	TAGKEYS(                     XKB_KEY_1,           0),
	TAGKEYS(                     XKB_KEY_2,           1),
	TAGKEYS(                     XKB_KEY_3,           2),
	TAGKEYS(                     XKB_KEY_4,           3),
	TAGKEYS(                     XKB_KEY_5,           4),
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_q,           quit,             {0} },
	{ MODKEY,                    XKB_KEY_b,           spawn,            {.v = browser} },
    { MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_Return,      spawn,            {.v = file_manager } },
    { MODKEY,                    XKB_KEY_x,           spawn,            {.v = powermenu } },
    { MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_n,           spawn,            SHCMD("networkmanager_dmenu --config ~/.config/networkmanager-dmenu/fuzzel.ini") },
    { MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_b,           spawn,            SHCMD("DMENU_BLUETOOTH_LAUNCHER='fuzzel --dmenu --minimal-lines' dmenu-bluetooth") },
    { 0,                         XKB_KEY_Print,       spawn,            SHCMD("(grim - | tee /tmp/pic-full-\"$(date '+%y%m%d-%H%M-%S').png\" | wl-copy --type image/png) && notify-send -t 1000 \"Screenshot saved to /tmp\"") },
	{ MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_s,           spawn,            SHCMD("(grim -g \"$(slurp)\" - | tee /tmp/pic-selected-\"$(date '+%y%m%d-%H%M-%S').png\" | wl-copy --type image/png) && notify-send -t 1000 \"Screenshot saved to /tmp\"") },
    //{ 0,                         XKB_KEY_Print,       spawn,            {.v = screenshot } },
    { MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_t,           spawn,            {.v = todo } },
    { MODKEY|WLR_MODIFIER_SHIFT, XKB_KEY_v,           spawn,            {.v = vpn } },
    { 0,                         XKB_KEY_XF86AudioRaiseVolume,      spawn,    SHCMD("volume-control up") },
    { 0,                         XKB_KEY_XF86AudioLowerVolume,      spawn,    SHCMD("volume-control down") },
    { 0,                         XKB_KEY_XF86AudioMute,             spawn,    SHCMD("volume-control mute") },
    { 0,                         XKB_KEY_XF86AudioMicMute,          spawn,    SHCMD("wpctl set-mute @DEFAULT_AUDIO_SOURCE@ toggle") },
    { 0,                         XKB_KEY_XF86MonBrightnessUp,       spawn,    SHCMD("brightness-control up") },
    { 0,                         XKB_KEY_XF86MonBrightnessDown,     spawn,    SHCMD("brightness-control down") },

	/* Ctrl-Alt-Backspace and Ctrl-Alt-Fx used to be handled by X server */
	{ WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_BackSpace, quit, {0} },
	/* Ctrl-Alt-Fx is used to switch to another VT, if you don't know what a VT is
	 * do not remove them.
	 */
#define CHVT(n) { WLR_MODIFIER_CTRL|WLR_MODIFIER_ALT,XKB_KEY_F##n, chvt, {.ui = (n)} }
	CHVT(1), CHVT(2), CHVT(3), CHVT(4), CHVT(5), CHVT(6),
	CHVT(7), CHVT(8), CHVT(9), CHVT(10), CHVT(11), CHVT(12),
};

static const Button buttons[] = {
	{ ClkLtSymbol, 0,      BTN_LEFT,   setlayout,      {.v = &layouts[0]} },
	{ ClkLtSymbol, 0,      BTN_RIGHT,  setlayout,      {.v = &layouts[2]} },
	{ ClkTitle,    0,      BTN_MIDDLE, zoom,           {0} },
	{ ClkStatus,   0,      BTN_MIDDLE, spawn,          {.v = termcmd} },
	{ ClkClient,   MODKEY, BTN_LEFT,   moveresize,     {.ui = CurMove} },
	{ ClkClient,   MODKEY, BTN_MIDDLE, togglefloating, {0} },
	{ ClkClient,   MODKEY, BTN_RIGHT,  moveresize,     {.ui = CurResize} },
	{ ClkTagBar,   0,      BTN_LEFT,   view,           {0} },
	{ ClkTagBar,   0,      BTN_RIGHT,  toggleview,     {0} },
	{ ClkTagBar,   MODKEY, BTN_LEFT,   tag,            {0} },
	{ ClkTagBar,   MODKEY, BTN_RIGHT,  toggletag,      {0} },
};

static const Axis axes[] = {
	/* example of volume control:
	{ MODKEY, AxisUp,   spawn, SHCMD("volume-up_EXAMPLE") },
	{ MODKEY, AxisDown, spawn, SHCMD("volume-down_EXAMPLE") }, */
	{ 0, 0, NULL, {0} },
	/* does nothing, but the array cannot be empty */
};
