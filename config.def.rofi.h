/* config.def.rofi.h — CDE + rofi 模板（make 缺 config.h 时复制此文件）
 * Super+Space=drun，Super+r=run；与 config.def.h 保持同步。
 */
/* See LICENSE file for copyright and license details. */

/* appearance */
static const unsigned int borderpx  = 5;        /* border pixel of windows */
static const unsigned int barborderpx = 5;      /* outer CDE frame around barwin (0 = off) */
/*
 * 虚拟标题厚 / 边厚（CDE：TitleHeight/BorderWidth = 20/5 = 4）。
 * 角长 = title_equiv + bw = (titleratio + 1) * borderpx。
 */
static const unsigned int titleratio = 4;
static const unsigned int gappx     = 5;        /* 窗间缝 + 栏下缝；CDE：左右/底贴边 */
static const unsigned int snap      = 32;       /* snap pixel */
static const unsigned int systraypinning = 0;   /* 0: sloppy systray follows selected monitor, >0: pin systray to monitor X */
static const unsigned int systrayonleft = 1;    /* 0: systray in the right corner, >0: systray on left of status text */
static const unsigned int systrayspacing = 2;   /* systray spacing */
/* 托盘图标边长 = bh * ratio（随栏高变）；1.0 铺满，<1 上下留白 */
static const float systrayiconratio = 0.75;
static const int systraypinningfailfirst = 1;   /* 1: if pinning fails, display systray on the first monitor, False: display systray on the last monitor */
static const int showsystray        = 1;        /* 0 means no systray */
static const int swallowfloating    = 0;        /* 1 means swallow floating windows by default */
static const int showbar            = 1;        /* 0 means no bar */
static const int topbar             = 1;        /* 0 means bottom bar */
/* 0 = 跟字体；>0 固定栏高(px)。走 fontconfig monospace（当前默认 SunSong） */
static const unsigned int barheight = 0;
static const char *fonts[]          = { "monospace:size=14" };
static const char dmenufont[]       = "monospace:size=14";
/* Gruvbox Dark — 与 st / neovim 对齐 */
static const char col_gray1[]       = "#282828"; /* bg */
static const char col_gray2[]       = "#3c3836"; /* border norm */
static const char col_gray3[]       = "#a89984"; /* fg muted */
static const char col_gray4[]       = "#ebdbb2"; /* fg */
static const char col_cyan[]        = "#458588"; /* dmenu sel bg / 边框 */
static const char col_arch[]        = "#7daea3"; /* Arch 图标底：Gruvbox Material blue */
static const char col_sel_fg[]      = "#fabd2f"; /* 选中 tag/标题字：Gruvbox 亮黄 */
/*
 * CDE/FVWM 边框色 — 对齐 ~/.fvwm/conf.d/10-colorsets.conf
 * Colorset 3/4 face；hi/sh 与同文件菜单对 #007070 的显式值一致，
 * 非激活按 Motif 常用算法从 face 推（+1/3 向白 / ×0.5）
 */
static const char col_cde_norm[]    = "#738373"; /* Colorset 3 bg */
static const char col_cde_sel[]     = "#007070"; /* Colorset 4 bg */
static const char col_borderhi[]    = "#40a0a0"; /* active hilight（同 Colorset 6/8） */
static const char col_borderhin[]   = "#a1afa1"; /* inactive hilight */
static const char col_bordersh[]    = "#004040"; /* active shadow（同 Colorset 6/8） */
static const char col_bordershn[]   = "#393c39"; /* inactive shadow */
static const char *colors[][3]      = {
	/*               fg         bg         border   */
	[SchemeNorm] = { col_gray3, col_gray1, col_cde_norm },
	[SchemeSel]  = { col_sel_fg, col_gray1, col_cde_sel },
	[SchemeArch] = { col_gray1, col_arch,  col_gray2 }, /* 栏左 Arch：深字 + Material 蓝底 */
};

/* tagging */
/* 栏最左 Arch 图标（Nerd Font nf-linux-archlinux）；空串 "" 关闭 */
static const char *archicon = "";
static const char *tags[] = { "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX" };

static const Rule rules[] = {
	/* xprop(1):
	 *	WM_CLASS(STRING) = instance, class
	 *	WM_NAME(STRING) = title
	 */
	/* class     instance  title           tags mask  isfloating  isterminal  noswallow  monitor */
	{ "Gimp",    NULL,     NULL,           0,         1,          0,           0,        -1 },
	{ "Firefox", NULL,     NULL,           1 << 8,    0,          0,          -1,        -1 },
	{ "St",      NULL,     NULL,           0,         0,          1,           0,        -1 },
	{ "Rofi",    NULL,     NULL,           0,         1,          0,           1,        -1 }, /* -normal-window：吃 CDE dec */
	{ "dmenu",   NULL,     NULL,           0,         1,          0,           1,        -1 }, /* -wm：吃 CDE dec */
	/* wechat.desktop + wechat_secend.desktop：均为 class=wechat → BackSpace 隐藏平铺、最右屏 */
	{ "wechat",  NULL,     NULL,           HIDDENTAG, 0,          0,           1,        -2 },
	{ NULL,      NULL,     "Event Tester", 0,         0,          0,           1,        -1 }, /* xev */
};

/* layout(s) */
static const float mfact     = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster     = 1;    /* number of clients in master area */
static const int resizehints = 1;    /* 1 means respect size hints in tiled resizals */
static const int refreshrate = 120;  /* refresh rate (per second) for client move/resize */

static const Layout layouts[] = {
	/* symbol     arrange function */
	{ "[T]",      tile },    /* first entry is default */
	{ "[F]",      NULL },    /* no layout function means floating behavior */
	{ "[M]",      monocle },
	{ "[TTT]",    bstack },       /* 主上，底栏左右分 */
	{ "[===]",    bstackhoriz },  /* 主上，底栏上下叠（竖屏） */
};

/* key definitions */
/* MacBook / 纯 X11：Super；与 Hyprland 同机时勿同时抢 Mod4 */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY,TAG) \
	{ MODKEY,                       KEY,      view,           {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask,           KEY,      toggleview,     {.ui = 1 << TAG} }, \
	{ MODKEY|ShiftMask,             KEY,      tag,            {.ui = 1 << TAG} }, \
	{ MODKEY|ControlMask|ShiftMask, KEY,      toggletag,      {.ui = 1 << TAG} },

/* helper for spawning shell commands in the pre dwm-5.0 fashion */
#define SHCMD(cmd) { .v = (const char*[]){ "/bin/sh", "-c", cmd, NULL } }

/* commands */
static char dmenumon[2] = "0"; /* component of dmenucmd, manipulated in spawn() */
/* -wm：交给 dwm 画 CDE 边框；-bw 0 避免与自绘框叠两层。输入行色在 SchemePrompt */
static const char *dmenucmd[] = { "dmenu_run", "-m", dmenumon, "-c", "-l", "5", "-wm", "-bw", "0", "-fn", dmenufont, "-nb", col_gray1, "-nf", col_gray3, "-sb", "#d79921", "-sf", col_gray1, NULL };
static const char *termcmd[]  = { "st", NULL };
/* Super+\：单实例浮动终端 dock（标题须与 floatdockname 一致） */
static const char floatdockname[] = "backslash";
static const char *floatdockcmd[] = { "st", "-t", "backslash", NULL }; /* 尺寸由 dwm 按可用区比例算 */
static const float floatdockfact = 0.80; /* 相对钉屏 wx/wy/ww/wh（已去 bar） */
/* 钉屏：-1 最左（mx 最小），-2 最右；>=0 为 Monitor.num */
static const int floatdockmon = -1; /* Super+\ → 左屏 */
static const int hiddentagmon = -2; /* Super+BackSpace → 右屏 */
static const char *xkillcmd[] = { "xkill", NULL };
static const char *slockcmd[] = { "slock", NULL };
/* 剪贴板历史：对齐本机 Hypr Super+V → X11 clipmenud + rofi-clip（列表截断） */
static const char *clipmenucmd[] = { "rofi-clip", NULL };
/* rofi：./install.sh x11:rofi → rofi-drun（.desktop）/ rofi-run（PATH 命令） */
static const char *roficmd[] = { "rofi-drun", NULL };
static const char *rofiruncmd[] = { "rofi-run", NULL };

#include <X11/XF86keysym.h>
#include "movestack.c"
/* 浮动窗步进方向：dx, dy 或 dw, dh；实际像素 = 方向 * snap */
static const int floatmvleft[]  = { -1,  0 };
static const int floatmvdown[]  = {  0, +1 };
static const int floatmvup[]    = {  0, -1 };
static const int floatmvright[] = { +1,  0 };
static const int floatrsh[]     = { -1,  0 }; /* 变窄 */
static const int floatrsj[]     = {  0, +1 }; /* 变高 */
static const int floatrsk[]     = {  0, -1 }; /* 变矮 */
static const int floatrsl[]     = { +1,  0 }; /* 变宽 */
static const Key keys[] = {
	/* modifier                     key        function        argument */
	/* 多媒体键（各笔记本通用；Mac 在 fnmode=2 时需按 Fn） */
	{ 0, XF86XK_AudioMute,          spawn, SHCMD("vol mute") },
	{ 0, XF86XK_AudioLowerVolume,   spawn, SHCMD("vol down") },
	{ 0, XF86XK_AudioRaiseVolume,   spawn, SHCMD("vol up") },
	{ 0, XF86XK_MonBrightnessDown,  spawn, SHCMD("bright down") },
	{ 0, XF86XK_MonBrightnessUp,    spawn, SHCMD("bright up") },
	/* Apple 键盘背光（机型相关；需要时取消注释并重编 dwm）
	{ 0, XF86XK_KbdBrightnessDown,  spawn, SHCMD("kbdbl down") },
	{ 0, XF86XK_KbdBrightnessUp,    spawn, SHCMD("kbdbl up") },
	*/
	{ MODKEY,                       XK_space,  spawn,          {.v = roficmd } },    /* rofi drun：.desktop */
	{ MODKEY,                       XK_r,      spawn,          {.v = rofiruncmd } }, /* rofi run：PATH 命令 */
	{ MODKEY,                       XK_v,      spawn,          {.v = clipmenucmd } }, /* 剪贴板历史 */
	{ ControlMask|Mod1Mask,         XK_l,      spawn,          {.v = slockcmd } }, /* 锁屏：固定 Ctrl+Alt+l */
	/* 截图：对齐 Hypr Super(+Alt)(+Shift)+P；scrot+剪贴板+swappy 预览 */
	{ MODKEY,                       XK_p,      spawn,          SHCMD("screenshot-x11 --now") },
	{ MODKEY|Mod1Mask,              XK_p,      spawn,          SHCMD("screenshot-x11 --win") },
	{ MODKEY|ShiftMask|Mod1Mask,    XK_p,      spawn,          SHCMD("screenshot-x11 --area") },
	{ MODKEY,                       XK_Return, spawn,          {.v = termcmd } },
	/* \ / `：浮动终端 dock；BackSpace：隐藏可平铺 tag（栏上不显示） */
	{ MODKEY,                       XK_grave,      togglefloatdock,   {0} },
	{ MODKEY,                       XK_backslash,  togglefloatdock,   {0} },
	{ MODKEY|ShiftMask,             XK_backslash,  tagfloatdock,      {0} },
	{ MODKEY|ControlMask,           XK_backslash,  tagfloatdockfollow,{0} },
	{ MODKEY,                       XK_BackSpace,  togglehiddentag,   {0} },
	{ MODKEY|ShiftMask,             XK_BackSpace,  taghidden,         {0} },
	{ MODKEY|ControlMask,           XK_BackSpace,  taghiddenfollow,   {0} },
	{ MODKEY,                       XK_b,      togglebar,      {0} },
	{ MODKEY,                       XK_j,      focusstack,     {.i = +1 } },
	{ MODKEY,                       XK_k,      focusstack,     {.i = -1 } },
	{ MODKEY,                       XK_h,      focusmaster,    {0} }, /* 焦点 → 主区（记原窗） */
	{ MODKEY,                       XK_l,      focusslave,     {0} }, /* 焦点 → 副区（记原窗） */
	{ MODKEY|ControlMask,           XK_h,      movefloatorshiftview, {.v = floatmvleft } }, /* 浮动左移；否则 tag 轮循 */
	{ MODKEY|ControlMask,           XK_l,      movefloatorshiftview, {.v = floatmvright } }, /* 浮动右移；否则 tag 轮循 */
	{ MODKEY|ControlMask,           XK_j,      movefloat,      {.v = floatmvdown } },
	{ MODKEY|ControlMask,           XK_k,      movefloat,      {.v = floatmvup } },
	{ MODKEY|ShiftMask,             XK_j,      movestack,      {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_k,      movestack,      {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_h,      zoom,           {0} }, /* 设为主/切换 */
	{ MODKEY|ShiftMask,             XK_l,      zoom,           {0} }, /* 同 zoom：主↔副 */
	{ MODKEY,                       XK_i,      incnmaster,     {.i = +1 } },
	{ MODKEY,                       XK_d,      incnmaster,     {.i = -1 } },
	/* Super+Alt：浮动窗改大小；比例改到 Super+Alt+Ctrl */
	{ MODKEY|Mod1Mask,              XK_h,      resizefloat,    {.v = floatrsh } },
	{ MODKEY|Mod1Mask,              XK_j,      resizefloat,    {.v = floatrsj } },
	{ MODKEY|Mod1Mask,              XK_k,      resizefloat,    {.v = floatrsk } },
	{ MODKEY|Mod1Mask,              XK_l,      resizefloat,    {.v = floatrsl } },
	{ MODKEY|Mod1Mask|ControlMask,  XK_h,      setmfact,       {.f = -0.05} },
	{ MODKEY|Mod1Mask|ControlMask,  XK_j,      setmfact,       {.f = -0.05} },
	{ MODKEY|Mod1Mask|ControlMask,  XK_k,      setmfact,       {.f = +0.05} },
	{ MODKEY|Mod1Mask|ControlMask,  XK_l,      setmfact,       {.f = +0.05} },
	{ MODKEY|ShiftMask,             XK_Return, zoom,           {0} }, /* 设为主窗口 */
	{ MODKEY|ControlMask,           XK_Return, cyclelayout,    {0} }, /* tile/===/TTT 循环 */
	{ MODKEY,                       XK_Tab,    focusmon,       {.i = +1 } }, /* 屏轮循 */
	{ MODKEY,                       XK_Escape, view,           {0} }, /* 上一个 tag 集 */
	{ MODKEY,                       XK_q,      killclient,     {0} },
	{ MODKEY|ShiftMask,             XK_q,      spawn,          {.v = xkillcmd } },
	{ MODKEY,                       XK_t,      togglefloating, {0} },
	{ MODKEY|ShiftMask,             XK_t,      setlayout,      {.v = &layouts[0]} }, /* tile 左右 */
	{ MODKEY,                       XK_m,      togglelayout,   {.v = &layouts[2]} },
	{ MODKEY|ShiftMask,             XK_m,      togglefullscreen, {0} },
	{ MODKEY|ShiftMask,             XK_f,      togglefakefullscreen, {0} },
	{ MODKEY,                       XK_u,      setlayout,      {.v = &layouts[3]} }, /* bstack */
	{ MODKEY,                       XK_o,      setlayout,      {.v = &layouts[4]} }, /* bstackhoriz */
	{ MODKEY,                       XK_0,      view,           {.ui = ~0 } },
	{ MODKEY|ShiftMask,             XK_0,      tag,            {.ui = ~0 } },
	{ MODKEY,                       XK_comma,  focusmon,       {.i = -1 } },
	{ MODKEY,                       XK_period, focusmon,       {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = -1 } },
	{ MODKEY|ShiftMask,             XK_period, tagmon,         {.i = +1 } },
	{ MODKEY,                       XK_minus,  setgaps,        {.i = -1 } },
	{ MODKEY,                       XK_equal,  setgaps,        {.i = +1 } },
	{ MODKEY|ShiftMask,             XK_equal,  setgaps,        {.i = 0 } },
	TAGKEYS(                        XK_1,                      0)
	TAGKEYS(                        XK_2,                      1)
	TAGKEYS(                        XK_3,                      2)
	TAGKEYS(                        XK_4,                      3)
	TAGKEYS(                        XK_5,                      4)
	TAGKEYS(                        XK_6,                      5)
	TAGKEYS(                        XK_7,                      6)
	TAGKEYS(                        XK_8,                      7)
	TAGKEYS(                        XK_9,                      8)
	{ MODKEY|ShiftMask,             XK_e,      quit,           {0} },
	{ MODKEY|ControlMask|ShiftMask, XK_q,      quit,           {1} },
};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle, ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
	/* click                event mask      button          function        argument */
	{ ClkLtSymbol,          0,              Button1,        setlayout,      {0} },
	{ ClkLtSymbol,          0,              Button3,        setlayout,      {.v = &layouts[2]} },
	{ ClkWinTitle,          0,              Button2,        zoom,           {0} },
	{ ClkStatusText,        0,              Button2,        spawn,          {.v = termcmd } },
	{ ClkClientWin,         MODKEY,         Button1,        movemouse,      {0} },
	{ ClkClientWin,         MODKEY,         Button2,        togglefloating, {0} },
	{ ClkClientWin,         MODKEY,         Button3,        resizemouse,    {0} },
	{ ClkTagBar,            0,              Button1,        view,           {0} },
	{ ClkTagBar,            0,              Button3,        toggleview,     {0} },
	{ ClkTagBar,            MODKEY,         Button1,        tag,            {0} },
	{ ClkTagBar,            MODKEY,         Button3,        toggletag,      {0} },
};

