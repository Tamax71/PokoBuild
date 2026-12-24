#include <stdio.h>
#include <modtopia/modtopia.h>
#define FIELD(x) printf(#x "=%zu\n",offsetof(MtHost,x))
int main(void) {
  FIELD(size); FIELD(game_build_id); FIELD(platform); FIELD(log); FIELD(hook);
  FIELD(reg_get); FIELD(reg_set); FIELD(vreg_get); FIELD(vreg_set);
  FIELD(mem_read); FIELD(mem_write); FIELD(module_base); FIELD(config_bool);
  FIELD(config_number); FIELD(on_config_changed);
  return 0;
}
