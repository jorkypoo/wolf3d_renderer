#include "gameloop.h"
#include "entity.h"

void Input(Game_Manager* Game) {
  const double rotspeed = 2.8 * Game->get_delta();
  const double movspeed = 2.5 * Game->get_delta();
  // const double movspeed = Game->player->param.get_movespeed() * Game->get_delta();
  const double mov_penalty = 0.6;
  // const double mov_penality = Game->player->get_movepenalty();

  SDL_Event e;
  while (SDL_PollEvent(&e)) {
    switch (e.type) {

      /* will exit the game loop and cleanup & shutdown */
      case SDL_EVENT_QUIT:
        Game->set_running_state(0);
        break;

      /* key presses */
      case SDL_EVENT_KEY_DOWN:
        switch (e.key.key) {
          case SDLK_F1:
            SDL_SetWindowFullscreen(Game->window, Game->is_borderless());
            Game->set_window_borderless(!Game->is_borderless());
            break;
          case SDLK_ESCAPE:
            Game->set_running_state(0);
            break;
          case SDLK_F2:
            add_random_itemdrop(3, {2,3});
            break;
          case SDLK_F3:
            if (Game->player->inv_size() != 0) {
              Weapon* eq = (Weapon*) Game->player->inv_get_from_index(0);
              Game->player->hand_equip(lefthand, eq);
              std::cout<<"player equipped in left hand "<<
              Game->player->hand_get_equipped(lefthand)->get_name()<<"\n";
            }
            break;
        } // e.key.key
    } // e.type
  }

  /* keyboard input */

  const bool* ks = SDL_GetKeyboardState(NULL);
  // moving players dir
  if (ks[SDL_SCANCODE_RIGHT])
    Game->player->rotate(-rotspeed);
  if (ks[SDL_SCANCODE_LEFT])
    Game->player->rotate(+rotspeed);

  // moving players position
  if (ks[SDL_SCANCODE_UP])
    Game->player->move(movspeed);
  if (ks[SDL_SCANCODE_DOWN])
    Game->player->move(-movspeed * mov_penalty);

  // send the state of the user's input to update their equipped weapons (if any)
  Game->player->attack_input_state_changed(righthand, ks[SDL_SCANCODE_Z]);
  Game->player->attack_input_state_changed(lefthand, ks[SDL_SCANCODE_X]);

  /* if (ks[SDL_SCANCODE_Z]) { // right main
    Game->player->hand_attack_main(righthand);
  } else {
    ;
  }
  if (ks[SDL_SCANCODE_X]) { // right alt
    Game->player->hand_attack_alt(righthand);
  } else {
    ;
  }
  if (ks[SDL_SCANCODE_SPACE]) { // left main
    Game->player->hand_attack_main(lefthand);
  } else {
    ;
  }
  if (ks[SDL_SCANCODE_LSHIFT]) { // left alt
    Game->player->hand_attack_alt(lefthand);
  } else {
    ;
  } */
}
