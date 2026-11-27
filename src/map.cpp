#include "map.h"

#define sq(n) (n*n)


// the gamemap of tiles
Tile GAMEMAP[MAPX*MAPY];

// this is just my way of organizing all the me- and user-defined tiles
// ill read them from a json files laaater but i just want somehting working
// allow for users to create their own lookup names - it doesn't have to be the filename!
static unordered_map<string, Tile> tiles;

// fogmap structure
// this could later be a dynamic array, to support multiple fogmaps
Color FOGMAP[NUM_FOGMAP_COLORS][FOGLEVELS][256];

// textures are loaded into ram & stored here
unordered_map<string, Color*> TEXTURES;

int Init_Gamemap(void) {
  // set everything to air idgaf
  for (int y = 0; y < MAPY; y++)
    for (int x = 0; x < MAPX; x++)
      GAMEMAP[MAPX * y + x] = tiles["air"];

  for (int y = 0; y < MAPY; y++)
    for (int x = 0; x < MAPX; x++) {
      if (!y || !x || y == MAPY-1 || x == MAPX-1)
        GAMEMAP[MAPX * y + x] = tiles["sandstone bricks"];

      if ((x == 5 && y == 7) || (x == 4 && y == 7))
        GAMEMAP[MAPX * y + x] = tiles["sandstone window"];

      if ((x == 3 && y == 5) || (x == 2 && y == 5))
        GAMEMAP[MAPX * y + x] = tiles["sandstone big window"];
    }

  return 1;
}
int Init_Map(void) {
  Init_Gamemap();

  return 1;
}

int Init_Fogmap(void) {
  // void generate_fogmap(color fm[NUM_FM_COLOURS][FOG_LEVELS][256], argb r, argb g, argb b) {
  // original function definition in C ^^
  // this'll read from a json file later, and create as many fog maps as the user wants...
  // for now ill use the original colour: 0x9E
  Color r = 0x9E;
  Color g = 0x9E;
  Color b = 0x9E;

  for (size_t l = 0; l < FOGLEVELS; l++) {
    int fog = (l * 256) / (FOGLEVELS - 1);

    for (size_t i = 0; i < 256; i++) {
      FOGMAP[FM_RED]  [l][i] = ((i * (255 - fog)) + (r * fog)) / 255;
      FOGMAP[FM_GREEN][l][i] = ((i * (255 - fog)) + (g * fog)) / 255;
      FOGMAP[FM_BLUE] [l][i] = ((i * (255 - fog)) + (b * fog)) / 255;
    }
  }

  return 1;
}

int Init_Textures(void) {
  // look in a specified mods folder too, so people can add their own textures
  // also, i should allow people to use their own lookup names
  json base_textures = io::read_json_file("data/map_textures.json");
  if (base_textures == nullptr) return 0;

  for (auto i = base_textures.begin(); i != base_textures.end(); i++) {
    json& cur = i.value();


    // default settings if the params were left out in the json file
    int air = 0;
    int decor = 0;
    int depth = 0;
    int floor = 0;
    int ceil = 0;
    int htrans = 0;
    int vtrans = 0;

    // the following parameters for tiles can be left unset
    if (!cur["is air"].empty()) air = cur["is air"];
    if (!cur["is decor"].empty()) decor = cur["is decor"];
    if (!cur["floor"].empty()) floor = cur["floor"];
    if (!cur["ceiling"].empty()) ceil = cur["ceiling"];
    if (!cur["horz transition"].empty()) htrans = cur["horz transition"];
    if (!cur["vert transition"].empty()) vtrans = cur["vert transition"];


    // these 3 parameters MUST be set & will throw an error if left unset in the json
    if (cur["depth"].empty()) {
      std::cerr<<"please provide an integer depth value in data/map_textures.json\n";
      return 0;
    }

    std::string tex_lookup;
    std::string tex_path;

    if (!cur["texture lookup name"].empty()) {
      tex_lookup = cur["texture lookup name"];
    } else {
      std::cerr<<"texture lookup name not provided in data/map_textures.json\n";
      return 0;
    }

    if (!cur["texture path"].empty()) {
      tex_path = cur["texture path"];
    } else {
      std::cerr<<"texture path not provided in data/map_textures.json\n";
      return 0;
    }

    // printf("map texture = %s\n", tex_lookup.c_str());

    Tile t = {air, decor, depth, floor, ceil, htrans, vtrans, tex_lookup, nullptr};

    if (!t.is_air) {
      TEXTURES[t.lookup_name] = new Color[sq(TEXSIZE)];
      load_image_to_buff(tex_path.c_str(), TEXTURES[t.lookup_name], TEXSIZE, TEXSIZE);
      t.texture = TEXTURES[t.lookup_name];
    }

    tiles[t.lookup_name] = t;
  }

  return 1;
}

int Init_Global_Textures(void) {
  if (!Init_Fogmap()) return 0;
  if (!Init_Textures()) return 0;

  return 1;
}

void Free_Textures(void) {
  for (const auto& pair : TEXTURES)
    delete pair.second;
}
