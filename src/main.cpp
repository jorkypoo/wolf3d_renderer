#include <iostream>

#include "def.h"
#include "game.h"
#include "gameloop.h"
#include "item.h"
#include "map.h"
#include "entity.h"
#include "entity_textures.h"

char WINDOWNAME[] = "Wolf3D in C++";

Player player(0.7);
Game_Manager Game(&player);

int main(int argv, char** argc) {
  if(!Game.Init(WINDOWNAME, WINDOWX, WINDOWY, PIXELX, PIXELY))
    std::cout << "erm oh well\n";

  Game.player->set_spawn_point(1.5, 1.5);
  // Game.player->hand_attack_main(righthand);

  // images are to be loaded into the global texture buffer here
  if (!Init_Global_Textures()) return 0;
  Init_Global_Sprites();
  Init_Entities();
  Init_Map();
  Init_Item_Descriptions();

  for (const auto& i : ITEM_DESCRIPTIONS)
    std::cout<<i.second->get_name()<<" with weight "<<i.second->get_weight()<<
    " with value "<<i.second->get_value()<<std::endl;

  add_entity("yuki onna", "yuki onna attack", {3,3});
  add_entity("none", "woodcrate1", {5,5});
  add_entity("none", "woodcrate1", {6,5});
  add_entity("none", "woodcrate1", {4,5});

  while (Game.is_running()) {
    Input(&Game);
    Update(&Game);
    Render(&Game);
    Deferred_Remove_Entities();
    Game.calculate_fps();
  }

  // cleanup
  Free_Entities();
  Free_Textures();
  Free_Sprites();
  Free_Item_Descriptions();

  return 0;
}
