#ifndef __FCCOLOR_H__
#define __FCCOLOR_H__

#define FC_SET_ALPHA(color, alpha) (((color) & 0xFFFFFF00) | (alpha))
#define FC_GET_R(color) (((color) >> 24) & 0xFF)
#define FC_GET_G(color) (((color) >> 16) & 0xFF)
#define FC_GET_B(color) (((color) >> 8)  & 0xFF)
#define FC_GET_A(color) ((color)         & 0xFF)
#define FC_TO_ARGB(rgba) (((rgba) & 0xFF) << 24) | (((rgba) >> 8) & 0xFFFFFF)
#define FC_TO_RRGGBBAA(aarrggbb) \
    ((((aarrggbb) & 0x00FF0000) >> 16) | \
     (((aarrggbb) & 0x0000FF00))        | \
     (((aarrggbb) & 0x000000FF) << 16)  | \
     (((aarrggbb) & 0xFF000000)))

#define FcBlueGrey50  0xeceff1ff
#define FcBlueGrey100 0xcfd8dcff
#define FcBlueGrey200 0xb0bec5ff
#define FcBlueGrey300 0x90a4aeff
#define FcBlueGrey400 0x78909cff
#define FcBlueGrey500 0x607d8bff
#define FcBlueGrey600 0x546e7aff
#define FcBlueGrey700 0x455a64ff
#define FcBlueGrey800 0x37474fff
#define FcBlueGrey900 0x263238ff
#define FcBlueGreyA100 0xcfd8dcff
#define FcBlueGreyA200 0xb0bec5ff
#define FcBlueGreyA400 0x78909cff
#define FcBlueGreyA700 0x455a64ff

#define FcRed50   0xffebeeff
#define FcRed100  0xffcdd2ff
#define FcRed200  0xef9a9aff
#define FcRed300  0xe57373ff
#define FcRed400  0xef5350ff
#define FcRed500  0xf44336ff
#define FcRed600  0xe53935ff
#define FcRed700  0xd32f2fff
#define FcRed800  0xc62828ff
#define FcRed900  0xb71c1cff
#define FcRedA100 0xff8a80ff
#define FcRedA200 0xff5252ff
#define FcRedA400 0xff1744ff
#define FcRedA700 0xd50000ff

#define FcBlue50   0xe3f2fdff
#define FcBlue100  0xbbdefbff
#define FcBlue200  0x90caf9ff
#define FcBlue300  0x64b5f6ff
#define FcBlue400  0x42a5f5ff
#define FcBlue500  0x2196f3ff
#define FcBlue600  0x1e88e5ff
#define FcBlue700  0x1976d2ff
#define FcBlue800  0x1565c0ff
#define FcBlue900  0x0d47a1ff
#define FcBlueA100 0x82b1ffff
#define FcBlueA200 0x448affff
#define FcBlueA400 0x2979ffff
#define FcBlueA700 0x2962ffff

#define FcGreen50   0xe8f5e9ff
#define FcGreen100  0xc8e6c9ff
#define FcGreen200  0xa5d6a7ff
#define FcGreen300  0x81c784ff
#define FcGreen400  0x66bb6aff
#define FcGreen500  0x4caf50ff
#define FcGreen600  0x43a047ff
#define FcGreen700  0x388e3cff
#define FcGreen800  0x2e7d32ff
#define FcGreen900  0x1b5e20ff
#define FcGreenA100 0xb9f6caff
#define FcGreenA200 0x69f0aeff
#define FcGreenA400 0x00e676ff
#define FcGreenA700 0x00c853ff

#define FcYellow50   0xfffde7ff
#define FcYellow100  0xfff9c4ff
#define FcYellow200  0xfff59dff
#define FcYellow300  0xfff176ff
#define FcYellow400  0xffee58ff
#define FcYellow500  0xffeb3bff
#define FcYellow600  0xfdd835ff
#define FcYellow700  0xfbc02dff
#define FcYellow800  0xf9a825ff
#define FcYellow900  0xf57f17ff
#define FcYellowA100 0xffff8dff
#define FcYellowA200 0xffff00ff
#define FcYellowA400 0xffea00ff
#define FcYellowA700 0xffd600ff

#define FcOrange50   0xfff3e0ff
#define FcOrange100  0xffe0b2ff
#define FcOrange200  0xffcc80ff
#define FcOrange300  0xffb74dff
#define FcOrange400  0xffa726ff
#define FcOrange500  0xff9800ff
#define FcOrange600  0xfb8c00ff
#define FcOrange700  0xf57c00ff
#define FcOrange800  0xef6c00ff
#define FcOrange900  0xe65100ff
#define FcOrangeA100 0xffd180ff
#define FcOrangeA200 0xffab40ff
#define FcOrangeA400 0xff9100ff
#define FcOrangeA700 0xff6d00ff

#define FcPurple50   0xf3e5f5ff
#define FcPurple100  0xe1bee7ff
#define FcPurple200  0xce93d8ff
#define FcPurple300  0xba68c8ff
#define FcPurple400  0xab47bcff
#define FcPurple500  0x9c27b0ff
#define FcPurple600  0x8e24aaff
#define FcPurple700  0x7b1fa2ff
#define FcPurple800  0x6a1b9aff
#define FcPurple900  0x4a148cff
#define FcPurpleA100 0xe040ffff
#define FcPurpleA200 0xd500f9ff
#define FcPurpleA400 0xbd00ffff
#define FcPurpleA700 0xaa00ffff

#define FcGrey50   0xfafafaff
#define FcGrey100  0xf5f5f5ff
#define FcGrey200  0xeeeeeeff
#define FcGrey300  0xe0e0e0ff
#define FcGrey400  0xbdbdbdff
#define FcGrey500  0x9e9e9eff
#define FcGrey600  0x757575ff
#define FcGrey700  0x616161ff
#define FcGrey800  0x424242ff
#define FcGrey900  0x212121ff

#define FcCyan50   0xe0f7fahf
#define FcCyan100  0xb2ebf2ff
#define FcCyan200  0x80deeaff
#define FcCyan300  0x4dd0e1ff
#define FcCyan400  0x26c6daff
#define FcCyan500  0x00bcd4ff
#define FcCyan600  0x00acc1ff
#define FcCyan700  0x0097a7ff
#define FcCyan800  0x00838fff
#define FcCyan900  0x006064ff
#define FcCyanA100 0x84ffffff
#define FcCyanA200 0x18ffffff
#define FcCyanA400 0x00e5ffff
#define FcCyanA700 0x00b8d4ff

#endif//__FCCOLOR_H__