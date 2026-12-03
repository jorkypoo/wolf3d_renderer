#include "item.h"
#include "entity.h"

int add_itemdrop(std::vector<Item*> is, v2 p) {
  // if (SPRITES.find("assets/itemdrop.png") == SPRITES.end()) {
  if (SPRITES.count("_itemdrop") == 0) {
    cout << "could not initialise itemdrop: itemdrop missing from SPRITES structure\n";
    return 0;
  }

  // create the sprite & its texture for the entity
  i_sprite_texture t = SPRITES["_itemdrop"];
  Sprite* dest = new Sprite(t.tex, t.num_frames, t.update_every, t.oneshot);

  // look up the correct entity params and stuff to initialise w/ constructor
  Item_Drop* e = new Item_Drop(dest, is, p);
  ENTITIES.push_back(e);

  return 1;
}

Item* spawn_random_item_two(void)
{
  int r = rand() % ITEM_DESCRIPTIONS.size();

  auto i = ITEM_DESCRIPTIONS.begin();
  for (int c = 0; c < r && i != ITEM_DESCRIPTIONS.end(); c++, i++) {}

  if (i == ITEM_DESCRIPTIONS.end())
    return nullptr;

  Item* dest = i->second->clone();
  return dest;
}

int add_random_itemdrop(int num_items, v2 pos) {
  if (SPRITES.find("_itemdrop") == SPRITES.end()) {
    cout << "could not initialise itemdrop: itemdrop missing from SPRITES structure\n";
    return 0;
  }

  // create the sprite & its texture for the entity
  i_sprite_texture t = SPRITES["_itemdrop"];
  Sprite* spr = new Sprite(t.tex, t.num_frames, t.update_every, t.oneshot);

  std::vector<Item*> rand_items;

  for (int i = 0; i < num_items; i++) {
    Item* dest = spawn_random_item();
    if (dest != nullptr)
      rand_items.push_back(dest);
  }

  // look up the correct entity params and stuff to initialise w/ constructor
  Item_Drop* e = new Item_Drop(spr, rand_items, pos);
  ENTITIES.push_back(e);

  return 1;
}

Item_Drop::~Item_Drop() {
  // errors may occur here if player's pick up item drop code is fucky
  auto i = items.begin();
  while (i != items.end()) {
    if ((*i) != nullptr) {
      delete (*i);
      i = items.erase(i);
    }
  }

}

// Item_Drop::Item_Drop(std::initializer_list<Item*> itms, v2 p) {
//   for (Item* i : itms)
//     if (i != nullptr)
//       items.push_back(i);
// }

void Item_Drop::update(const Game_Manager* game) {
  // std::cout<<"hi from item drop! auau\n";
}

void Item_Drop::on_interaction(const Game_Manager* game) {
  game->player->inv_add(this->get_items());
  this->remove();
}

void Item_Drop::add_items(std::vector<Item*> drops) {
  for (Item* i : drops) if (i != nullptr) items.push_back(i);
}

std::vector<Item*>& Item_Drop::get_items() {
  return items;
}

