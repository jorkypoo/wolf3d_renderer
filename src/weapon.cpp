#include "item.h"
#include "entity.h"
#include <iostream>
#include <new>

/////////////////
///// inits /////
/////////////////

anim_type get_animtype_from_str(std::string s)
{
  if (!strcmp(s.c_str(), "oneshot"))    return anim_oneshot;
  if (!strcmp(s.c_str(), "continuous")) return anim_continuous;
  return anim_na;
}

int handle_weapon_init_errors(json& cur, std::string name)
{
  if (io::empty(cur, "damage")) {
    fprintf(stderr, "no damage parameters for weapon: %s\n",name.c_str());
    return 0;
  }

  if (io::empty(cur,"animation")) {
    fprintf(stderr, "no animation parameters for weapon: %s\n",name.c_str());
    return 0;
  }

  // animation params
  json& anim = cur["animation"];
  if (anim["textures"].size() == 0) {
    fprintf(stderr, "please assign at least one texture for: %s\n",name.c_str());
    return 0;
  }

  if (io::empty(anim,"type")) {
    fprintf(stderr, "no animation type for weapon: %s (either 'oneshot' or 'continuous')\n",name.c_str());
    return 0;
  }

  if (io::empty(anim,"update every")) {
    fprintf(stderr, "please set texture update every param for weapon: %s\n",name.c_str());
    return 0;
  }

  if (io::empty(anim,"texture lookup name")) {
    fprintf(stderr, "please set texture look up name for weapon: %s\n",name.c_str());
    return 0;
  }

  return 1;
}

int Init_Item_Weapons(void)
{
  json weapons = io::read_json_file("data/weapons.json");
  if (weapons.empty()) {
    std::cerr<<"failed to open data/weapons.json\n";
    return 0;
  }

  for (auto i = weapons.begin(); i != weapons.end(); i++) {
    json& cur = i.value();

    if (io::empty(cur, "name"))
      continue;
    std::string name = io::getstr(cur,"name");

    if (!handle_weapon_init_errors(cur,name))
      continue;

    // item parameters
    uint we = (io::empty(cur,"weight")) ? 1 : io::getuint(cur,"weight");
    uint vl = (io::empty(cur,"value")) ? 1 : io::getuint(cur,"value");

    // damage params
    json& atk = cur["damage"];

    std::string sphys = "none";
    if (!io::empty(atk,"physical damage"))
      sphys = atk["physical damage"];

    uint pamt = 0;
    if (!atk["physical amount"].empty())
      pamt = atk["physical amount"];

    std::string selm = "none";
    if (!atk["elemental damage"].empty())
      selm= atk["elemental damage"];

    uint eamt = 0;
    if (!atk["elemental amount"].empty())
      eamt = atk["elemental amount"];

    PhysicalDamages pdmg = get_pdmg_from_string(sphys);
    ElementalDamages edmg = get_edmg_from_string(selm);

    // animation params
    json& anim = cur["animation"];

    std::string tex_lookup = (io::empty(anim,"texture lookup name"))
                              ? "" : io::getstr(anim,"texture lookup name");
    if (SPRITES.count(tex_lookup) > 0) {
      std::cerr<<"texture already exitst under the texture lookup name: "<<tex_lookup<<"\n";
      continue;
    }

    size_t num_textures = io::getsize(cur,"textures");
    Color* c = new (std::nothrow) Color[sq(OBJSIZE) * num_textures];
    if (c == nullptr) {
      fprintf(stderr, "failed to initialise the texture for: %s\n", name.c_str());
      continue;
    }

    SPRITES[tex_lookup].tex = c;

    uint64 update_every = anim["update every"];
    std::string stype = anim["type"];
    anim_type type = get_animtype_from_str(stype);
    if (type == anim_na) {
      fprintf(stderr, "animation type of %s for weapon %s is invalid; setting to one-shot!\n",
              stype.c_str(),name.c_str());
      type = anim_oneshot;
    }

    for (size_t i = 0; i < num_textures; i++) {
      unsigned offset = i*sq(EQSIZE);
      std::string tpath = anim["textures"][i];
      load_image_to_buff(tpath.c_str(), SPRITES[tex_lookup].tex + offset,
                         OBJSIZE, OBJSIZE);
    }

    // improve the fucking straightsword constructor man
    // and the wepaon one toooooooo
    ITEM_DESCRIPTIONS[name] = new Weapon(name,we,vl,tex_lookup,c,num_textures,
                                         type,update_every,pdmg,pamt,edmg,eamt);

  } // for each item in the json file

  return 1;
}


///////////////////////////
///// straight swords /////
///////////////////////////

StraightSword::StraightSword(std::string path, std::string id) {
  set_default_item_params("straight sword",1,1);

  // maybe weapons should use their own structure? idk
  i_sprite_texture info = SPRITES["assets/sword.png"];
  anim_type type = info.oneshot ? anim_oneshot : anim_continuous;
  update_weapon_animation_info(type, info.num_frames, info.update_every);
  update_equipped_texture(info.tex);

  update_weapon_lookup_names("assets/sword.png");
  Damage d = Damage();
  update_weapon_damage_params(d);
}

Item* StraightSword::clone() {
  return new StraightSword(*this);
}

void StraightSword::attack() {
  std::cout<<"attacking with "<<get_name()<<"!\n";
  return;
}

///////////////////////
///// weapon base /////
///////////////////////

Weapon::Weapon() {
  attacking = 0;
  num_frames = 0;
  update_every = 0;
  frame_num = 0;
  timer_time = 0;
  timer_last_update = 0;
  oneshot = 0;
  update = 0;
  continuous = 0;
  active = 0;
  texture = nullptr;
}

Item* Weapon::clone() {
  return new Weapon(*this);
}

void Weapon::update_equipped_texture(std::string lookup) {
  if (!SPRITES.count(lookup)) return;

  i_sprite_texture info = SPRITES[lookup];
  texture = info.tex;
  num_frames = info.num_frames;
  update_every = info.update_every;
}

void Weapon::update_equipped_texture(Color* tex) {
  if (!tex) return;

  texture = tex;
}

void Weapon::update_animation(void) {
  if (texture == nullptr) {
    if (!SPRITES.count(tex_lookup_name)) return;
    texture = SPRITES[tex_lookup_name].tex;
  }

  if (oneshot && update) { // it's a one-shot aniamtion - update accordingly
    timer_time = SDL_GetTicksNS();
    int should_update = timer_time - timer_last_update >=
                        NS_IN_MS(update_every);

    if (should_update) {
      frame_num++;
      // std::cout<<"player attacking with weapon\n";

      if (frame_num >= num_frames) { // animation is complete
        frame_num = 0;
        update = 0;
      }
      timer_last_update = timer_time;
    }
  }

  // continuous animations will display the first frame when not active
  // and display 1-num_frames whilst the thingy is active
  // this will probably work idk

  if (continuous) {
    if (!active) { // button is currently not being pressed
      frame_num = 0;

    } else {
      timer_time = SDL_GetTicksNS();
      int should_update = timer_time - timer_last_update >=
                          NS_IN_MS(update_every);

      if (should_update) {
        frame_num++;
        // std::cout<<"player attacking with weapon\n";

        if (frame_num >= num_frames) { // animation is complete
          frame_num = 1;
        }
        timer_last_update = timer_time;
      }
    }
  }

  /*
  if (continuous) { // it's a continuous animation - timers not really needed!
    if (active && !attacking) {
      attacking = 1; // prevent continuous texture lookup

      // std::cout<<"player blocking\n";
      if (TEXTURES.count(atk_tex_lookup_name)) {
        texture = TEXTURES[atk_tex_lookup_name];
      } else {
        ; // do something idk the texture wasnt found bro
      }

    } else if (!active && attacking) { // attack is not active and must go back to
      attacking = 0;

      // std::cout<<"player not blocking\n";
      if (TEXTURES.count(idle_tex_lookup_name)) {
        texture = TEXTURES[idle_tex_lookup_name];
      } else {
        ; // do something idk the texture wasnt found bro
      }
    }
  }
  */

}
