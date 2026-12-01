#if defined(linux) || defined(__linux__)
#ifndef FCWINDOW_FCWINDOWGL_X11_ATOMS_H
#define FCWINDOW_FCWINDOWGL_X11_ATOMS_H

#define FC_WINDOWGL_X11_REGISTERED_ATOMS 17

#define FC_X11_ATOM_WM_DELETE_WINDOW(pPlatform)                 (pPlatform->mAtoms[0])
#define FC_X11_ATOM_WM_GL_ERROR(pPlatform)                      (pPlatform->mAtoms[1])
#define FC_X11_ATOM_WM_PROTOCOLS(pPlatform)                     (pPlatform->mAtoms[2])
#define FC_X11_ATOM__NET_WM_STATE(pPlatform)                    (pPlatform->mAtoms[3])
#define FC_X11_ATOM__NET_WM_STATE_MODAL(pPlatform)              (pPlatform->mAtoms[4])
#define FC_X11_ATOM__NET_WM_STATE_STICKY(pPlatform)             (pPlatform->mAtoms[5])
#define FC_X11_ATOM__NET_WM_STATE_MAXIMIZED_VERT(pPlatform)     (pPlatform->mAtoms[6])
#define FC_X11_ATOM__NET_WM_STATE_MAXIMIZED_HORZ(pPlatform)     (pPlatform->mAtoms[7])
#define FC_X11_ATOM__NET_WM_STATE_SHADED(pPlatform)             (pPlatform->mAtoms[8])
#define FC_X11_ATOM__NET_WM_STATE_SKIP_TASKBAR(pPlatform)       (pPlatform->mAtoms[9])
#define FC_X11_ATOM__NET_WM_STATE_SKIP_PAGER(pPlatform)         (pPlatform->mAtoms[10])
#define FC_X11_ATOM__NET_WM_STATE_HIDDEN(pPlatform)             (pPlatform->mAtoms[11])
#define FC_X11_ATOM__NET_WM_STATE_FULLSCREEN(pPlatform)         (pPlatform->mAtoms[12])
#define FC_X11_ATOM__NET_WM_STATE_ABOVE(pPlatform)              (pPlatform->mAtoms[13])
#define FC_X11_ATOM__NET_WM_STATE_BELOW(pPlatform)              (pPlatform->mAtoms[14])
#define FC_X11_ATOM__NET_WM_STATE_DEMANDS_ATTENTION(pPlatform)  (pPlatform->mAtoms[15])
#define FC_X11_ATOM_XKLAVIER_STATE(pPlatform)                   (pPlatform->mAtoms[16])

static const char* s_GL_X11_Atoms[FC_WINDOWGL_X11_REGISTERED_ATOMS] = {
		"WM_DELETE_WINDOW",
		"WM_GL_ERROR",
		"WM_PROTOCOLS",
		"_NET_WM_STATE",
		"_NET_WM_STATE_MODAL",
		"_NET_WM_STATE_STICKY",
		"_NET_WM_STATE_MAXIMIZED_VERT",
		"_NET_WM_STATE_MAXIMIZED_HORZ",
		"_NET_WM_STATE_SHADED",
		"_NET_WM_STATE_SKIP_TASKBAR",
		"_NET_WM_STATE_SKIP_PAGER",
		"_NET_WM_STATE_HIDDEN",
		"_NET_WM_STATE_FULLSCREEN",
		"_NET_WM_STATE_ABOVE",
		"_NET_WM_STATE_BELOW",
		"_NET_WM_STATE_DEMANDS_ATTENTION",
		"XKLAVIER_STATE",
};

#endif //FCWINDOW_FCWINDOWGL_X11_ATOMS_H
#endif //linux