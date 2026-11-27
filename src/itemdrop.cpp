#include "item.h"
#include "entity.h"

int add_itemdrop(std::vector<Item*> is, v2 p) {
  // if (SPRITES.find("assets/itemdrop.png") == SPRITES.end()) {
  if (SPRITES.count("itemdrop") == 0) {
    cout << "could not initialise itemdrop: itemdrop missing from SPRITES structure\n";
    return 0;
  }

  // create the sprite & its texture for the entity
  i_sprite_texture t = SPRITES["itemdrop"];
  Sprite* dest = new Sprite(t.tex, t.num_frames, t.update_every, t.oneshot);

  // look up the correct entity params and stuff to initialise w/ constructor
  Item_Drop* e = new Item_Drop(dest, is, p);
  ENTITIES.push_back(e);

  return 1;
}

int add_random_itemdrop(int num_items, v2 pos) {
  if (SPRITES.find("itemdrop") == SPRITES.end()) {
    cout << "could not initialise itemdrop: itemdrop missing from SPRITES structure\n";
    return 0;
  }

  // create the sprite & its texture for the entity
  i_sprite_texture t = SPRITES["itemdrop"];
  Sprite* dest = new Sprite(t.tex, t.num_frames, t.update_every, t.oneshot);

  // look up the correct entity params and stuff to initialise w/ constructor
  Item_Drop* e = new Item_Drop(dest, num_items, pos);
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
  for (Item* i : items) std::cout<<"item in item drop is "<<i->get_name()<<std::endl;
  game->player->inv_add(this->get_items());
  this->remove();
}

void Item_Drop::add_items(std::vector<Item*> drops) {
  for (Item* i : drops) if (i != nullptr) items.push_back(i);
}

std::vector<Item*>& Item_Drop::get_items() {
  return items;
}

