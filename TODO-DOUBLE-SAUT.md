# TODO-DOUBLE-SAUT.md - Plan double saut + plateformes 500-600px

1. ✅ Créer ce TODO
2. ☐ Edit header/Player.hpp : ajouter `bool doubleJumpAvailable_;` in private
3. ☐ Edit cpp/player.cpp : 
   - Constructor: `doubleJumpAvailable_ = true;`
   - jump(): `if (doubleJumpAvailable_) { velocityY_ = JUMP_FORCE/1.1; doubleJumpAvailable_=false; jumping_=true; }`
   - landOnPlatform/checkGround: `doubleJumpAvailable_ = true;`
4. Edit cpp/Game.cpp: platforms `500.f + rand()%101` (500-600px)
5. git add/commit/push to new branch blackboxai/double-jump
6. Test: ./output/main.exe (double space pour 2e saut)

**Objectif : 2 sauts max, reset on land**

