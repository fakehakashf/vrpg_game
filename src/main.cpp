#include "raylib.h"
#include "Warrior.h"
#include "Mage.h"
#include "Archer.h"
#include "Healer.h"
#include "Goblin.h"
#include "Dragon.h"
#include "Boss.h"
#include "BattleSystem.h"
#include "GameWorld.h"
#include "Shop.h"
#include "SaveLoad.h"
#include "BattleCell.h"
#include "ShopCell.h"
#include "SaveCell.h"
#include <memory>
#include <string>
#include <vector>
#include <cmath>
#include <cstring>

static const int SW = 1024;
static const int SH = 768;

static const Color C_BG       = { 12,  14,  23,  255 };
static const Color C_PANEL    = { 22,  26,  46,  255 };
static const Color C_ACCENT   = { 230, 160,  40,  255 };
static const Color C_RED      = { 210,  55,  55,  255 };
static const Color C_GREEN    = { 60,  200,  90,  255 };
static const Color C_BLUE     = { 60,  130, 220,  255 };
static const Color C_PURPLE   = { 160,  60, 210,  255 };
static const Color C_MANA     = { 60,  120, 220,  255 };
static const Color C_DARK     = { 18,  20,  35,  255 };
static const Color C_TEXT     = { 230, 225, 215,  255 };
static const Color C_SUBTEXT  = { 140, 135, 125,  255 };
static const Color C_HOVER    = { 255, 200,  80,  255 };
static const Color C_DISABLED = {  60,  60,  70,  255 };

enum class Screen {
    TITLE, CHAR_SELECT, MAP, BATTLE, INVENTORY, SHOP_SCREEN, GAME_OVER, VICTORY
};

// ═══════════════════════════════════════════════════════════════════
//  GLOBAL TEXTURES
//  type: 0=Warrior 1=Mage 2=Archer 3=Healer 4=Goblin 5=Dragon 6=Boss
// ═══════════════════════════════════════════════════════════════════
static Texture2D g_charTex[7]; // 0-3 heroes, 4-6 enemies

static void LoadCharTextures() {
    g_charTex[0] = LoadTexture("assets/characters/warrior.png");
    g_charTex[1] = LoadTexture("assets/characters/mage.png");
    g_charTex[2] = LoadTexture("assets/characters/archer.png");
    g_charTex[3] = LoadTexture("assets/characters/healer.png");
    g_charTex[4] = LoadTexture("assets/enemies/goblin.png");
    g_charTex[5] = LoadTexture("assets/enemies/dragon.png");
    g_charTex[6] = LoadTexture("assets/enemies/boss.png");
}

static void UnloadCharTextures() {
    for(int i = 0; i < 7; i++) UnloadTexture(g_charTex[i]);
}

// ═══════════════════════════════════════════════════════════════════
//  HELPER UI
// ═══════════════════════════════════════════════════════════════════
static void DrawBar(int x,int y,int w,int h,int cur,int max,Color fill,Color bg){
    DrawRectangle(x,y,w,h,bg);
    if(max>0){int f=(int)((float)cur/max*w);if(f>0)DrawRectangle(x,y,f,h,fill);}
    DrawRectangleLines(x,y,w,h,C_SUBTEXT);
    std::string t=std::to_string(cur)+"/"+std::to_string(max);
    DrawText(t.c_str(),x+6,y+(h-15)/2,15,C_TEXT);
}

static bool DrawButton(int x,int y,int w,int h,const char* label,Color base,bool enabled=true){
    Rectangle r{(float)x,(float)y,(float)w,(float)h};
    bool hov=enabled&&CheckCollisionPointRec(GetMousePosition(),r);
    DrawRectangleRec(r,!enabled?C_DISABLED:(hov?C_HOVER:base));
    DrawRectangleLinesEx(r,2,enabled?C_ACCENT:C_DISABLED);
    int tw=MeasureText(label,22);
    DrawText(label,x+(w-tw)/2,y+(h-22)/2,22,(!enabled?C_SUBTEXT:(hov?C_DARK:C_TEXT)));
    return hov&&IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

static void DrawPanel(int x,int y,int w,int h){
    DrawRectangle(x,y,w,h,C_PANEL);
    DrawRectangleLines(x,y,w,h,C_ACCENT);
}

// ═══════════════════════════════════════════════════════════════════
//  DRAW CHARACTER using PNG sprite
//  cx,cy = bottom-center of character
//  type: 0=Warrior 1=Mage 2=Archer 3=Healer 4=Goblin 5=Dragon 6=Boss
//  state: 0=idle  1=attack  2=hurt  3=dead  4=cast
// ═══════════════════════════════════════════════════════════════════
static void DrawCharacter(int cx, int cy, int type, int state,
                          float stateT, float animT, bool facingRight, float scale=1.f) {

    if(state==3 && stateT>0.9f) return;

    Texture2D& tex = g_charTex[type];

    // Placeholder agar texture load na ho
    if(tex.id == 0) {
        static Color placeholderColors[] = {
            {210,55,55,255},{60,130,220,255},{60,200,90,255},{160,60,210,255},
            {80,140,60,255},{180,40,20,255},{120,0,180,255}
        };
        int pw=(int)(60*scale), ph=(int)(100*scale);
        DrawRectangle(cx-pw/2, cy-ph, pw, ph, placeholderColors[type%7]);
        DrawRectangleLines(cx-pw/2, cy-ph, pw, ph, WHITE);
        return;
    }

    // ── Sprite sheet frame select karo ──────────────────────────
    // frameIndex: 0=idle, 1=attack, 2=hurt
    int frameIndex = 0;
    if(state==1 || state==4) frameIndex = 1; // attack / cast
    if(state==2)             frameIndex = 2; // hurt
    // state==3 (dead) → idle frame use karo, rotation se handle hoga

    Rectangle src;

    if(type==0 || type==2 || type==3) {
        // Warrior(0), Archer(2), Healer(3) — vertical sheet 848x1264
        // 3 rows: row0=idle(y=0), row1=attack(y=421), row2=hurt(y=842)
        float frameH = 1264.f / 3.f; // 421.33px
        src = { 0.f, frameIndex * frameH, 848.f, frameH };

    } else if(type==1) {
        // Mage(1) — horizontal sheet 1408x768
        // 3 cols: col0=idle(x=0), col1=attack(x=469), col2=hurt(x=938)
        float frameW = 1408.f / 3.f; // 469.33px
        src = { frameIndex * frameW, 0.f, frameW, 768.f };

    } else {
        // Goblin(4), Dragon(5), Boss(6) — single 1024x1024
        src = { 0.f, 0.f, 1024.f, 1024.f };
    }

    // ── Target display size ──────────────────────────────────────
    float targetH[] = {130.f, 140.f, 125.f, 125.f, 100.f, 170.f, 160.f};
    float th = targetH[type] * scale;
    float tw = th * (fabsf(src.width) / src.height);

    // ── Animation offsets ────────────────────────────────────────
    float bobY   = (state==0) ? sinf(animT*2.5f)*3.f*scale : 0.f;
    float lungeX = 0.f, shakeX = 0.f;
    Color tint   = WHITE;
    float rotation = 0.f;

    if(state==1) { // Attack lunge
        float prog=(stateT<0.35f)?stateT/0.35f:(stateT<0.6f)?(0.6f-stateT)/0.25f:0.f;
        lungeX=prog*40.f*scale*(facingRight?1.f:-1.f);
        bobY=-prog*8.f*scale;
    }
    if(state==4) { // Cast — float + blue glow
        bobY=-sinf(stateT*8.f)*7.f*scale;
        tint={200,220,255,255};
    }
    if(state==2) { // Hurt — shake + red tint
        shakeX=sinf(stateT*50.f)*5.f*scale;
        float a=fmaxf(0.f,fminf(1.f,(stateT<0.15f)?stateT/0.15f:(0.4f-stateT)/0.25f));
        lungeX=-a*25.f*scale*(facingRight?1.f:-1.f);
        tint={255,(unsigned char)(200*(1.f-a*0.6f)),(unsigned char)(200*(1.f-a*0.6f)),255};
    }
    if(state==3) { // Death — fall sideways + fade
        float prog=fminf(stateT/0.6f,1.f);
        rotation=prog*(facingRight?90.f:-90.f);
        lungeX=prog*40.f*(facingRight?1.f:-1.f)*scale;
        bobY=prog*30.f*scale;
        float fade=1.f-fmaxf(0.f,(stateT-0.6f)/0.4f);
        tint={255,255,255,(unsigned char)(fade*255)};
    }

    float drawX=cx+lungeX+shakeX;
    float drawY=cy+bobY;

    // Flip karo agar enemy (facing left)
    if(!facingRight) src.width = -fabsf(src.width);

    Rectangle dst = { drawX-tw/2.f, drawY-th, tw, th };
    Vector2 origin = { tw/2.f, th }; // bottom-center rotation point

    DrawTexturePro(tex, src, dst, origin, rotation, tint);

    // Hurt red flash overlay
    if(state==2 && stateT<0.15f) {
        float a=(0.15f-stateT)/0.15f;
        DrawTexturePro(tex, src, dst, origin, rotation,
                       {255,80,80,(unsigned char)(a*150)});
    }

    // Hit sparks
    if(state==2 && stateT<0.3f) {
        float p=stateT/0.3f;
        for(int i=0;i<6;i++){
            float angle=i*60.f*DEG2RAD+p*3.14f;
            DrawCircle((int)(drawX+cosf(angle)*p*30.f*scale),
                       (int)((drawY-th*0.5f)+sinf(angle)*p*25.f*scale),
                       (int)((1.f-p)*5*scale),{255,200,50,255});
        }
    }
}

// ═══════════════════════════════════════════════════════════════════
//  DRAW SPELL EFFECTS
// ═══════════════════════════════════════════════════════════════════
static void DrawSpellFX(int fromX, int fromY, int toX, int toY, int type, float t) {
    if(t < 0.f) return;
    float prog = fminf(t / 0.6f, 1.f);

    switch(type){
        case 0:{ // Warrior Power Strike — ground shockwave
            int r = (int)(prog * 90);
            DrawRing({(float)toX,(float)toY}, (float)(r-6), (float)(r+6), 0,360,24,
                     {255,200,50,(unsigned char)(220*(1-prog))});
            for(int i=0;i<8;i++){
                float a = i*45.f*DEG2RAD;
                DrawLine(toX, toY,
                         toX+(int)(cosf(a)*r*1.4f),
                         toY+(int)(sinf(a)*r*1.4f),
                         {255,220,80,(unsigned char)(180*(1-prog))});
            }
            if(prog > 0.5f){
                float ip = (prog-0.5f)/0.5f;
                DrawCircle(toX,toY,(int)(ip*50),{255,150,0,(unsigned char)(120*(1-ip))});
            }
            break;
        }
        case 1:{ // Mage Fireball — traveling ball
            int fx = fromX+(int)(prog*(toX-fromX));
            int fy = fromY+(int)(prog*(toY-fromY));
            // Trail
            for(int ti=1;ti<10;ti++){
                float tp = prog - ti*0.035f; if(tp<0) break;
                int tx2 = fromX+(int)(tp*(toX-fromX));
                int ty2 = fromY+(int)(tp*(toY-fromY));
                DrawCircle(tx2,ty2,(int)((10-ti)*2.2f),{255,(unsigned char)(140-ti*12),0,(unsigned char)(180-ti*18)});
            }
            // Core fireball
            DrawCircle(fx,fy,26,{255,60,0,220});
            DrawCircle(fx,fy,16,{255,180,0,255});
            DrawCircle(fx,fy,7,{255,255,200,255});
            // Orbiting sparks
            for(int oi=0;oi<5;oi++){
                float oa = t*8.f+oi*1.256f;
                DrawCircle(fx+(int)(cosf(oa)*18),fy+(int)(sinf(oa)*18),4,{255,140,0,200});
            }
            // Impact
            if(prog>0.88f){
                float ip=(prog-0.88f)/0.12f;
                DrawCircle(toX,toY,(int)(ip*70),{255,80,0,(unsigned char)(200*(1-ip))});
                DrawCircle(toX,toY,(int)(ip*40),{255,200,50,(unsigned char)(180*(1-ip))});
            }
            break;
        }
        case 2:{ // Archer Multi-Shot — 3 fire arrows
            for(int ai=0;ai<3;ai++){
                float ap = fminf(prog + ai*0.08f, 1.f);
                int ax = fromX+(int)(ap*(toX-fromX));
                int ay = fromY+(int)(ap*(toY-fromY))+(ai-1)*22;
                // Arrow shaft
                DrawLineEx({(float)(ax-35),(float)ay},{(float)ax,(float)ay},3,{160,130,70,255});
                // Arrowhead
                DrawTriangle({(float)ax,(float)ay},
                             {(float)(ax-14),(float)(ay-6)},
                             {(float)(ax-14),(float)(ay+6)},{200,170,80,255});
                // Fire tip
                DrawCircle(ax,ay,7,{255,120,0,200});
                DrawCircle(ax,ay,4,{255,220,0,255});
                // Flame trail
                for(int fi=1;fi<4;fi++)
                    DrawCircle(ax-fi*9,ay,(int)((4-fi)*2.5f),{255,(unsigned char)(80+fi*30),0,(unsigned char)(150-fi*40)});
            }
            break;
        }
        case 3:{ // Healer Holy Light — rising golden beam on self
            float beam = 1.f - fabsf(sinf(t*8.f))*0.25f;
            int beamH  = (int)(prog * 140);
            // Beam
            DrawRectangle(fromX-10, fromY-beamH, 20, beamH,
                          {255,240,100,(unsigned char)(140*beam)});
            DrawRectangle(fromX-5, fromY-beamH, 10, beamH,
                          {255,255,220,(unsigned char)(200*beam)});
            // Top glow
            DrawCircle(fromX, fromY-beamH, (int)(22*(1.f-prog*0.4f)),
                       {255,255,180,(unsigned char)(220*(1-prog))});
            // Orbiting sparkles
            for(int si=0;si<12;si++){
                float sa = si*30.f*DEG2RAD + t*3.5f;
                float r2 = 30.f + sinf(t*5+si)*10.f;
                DrawCircle(fromX+(int)(cosf(sa)*r2),
                           fromY-(beamH/2)+(int)(sinf(sa)*14),
                           4, {255,230,80,(unsigned char)(180*(1-prog))});
            }
            // Holy cross flash at peak
            if(prog > 0.7f){
                float ip = (prog-0.7f)/0.3f;
                DrawRectangle(fromX-40, fromY-beamH/2-5, 80, 10,
                              {255,255,200,(unsigned char)(160*(1-ip))});
                DrawRectangle(fromX-5, fromY-beamH/2-40, 10, 80,
                              {255,255,200,(unsigned char)(160*(1-ip))});
            }
            break;
        }
    }
}

// ═══════════════════════════════════════════════════════════════════
//  CLASS SELECTION INFO
// ═══════════════════════════════════════════════════════════════════
struct ClassInfo{ const char* name; const char* desc; int hp,mana,atk,def,spd; Color color; };
static ClassInfo classes[4]={
    {"Warrior","Melee fighter\nhigh HP & defense\nSpell: Power Strike",150,50,18,14,8,C_RED},
    {"Mage","Powerful spellcaster\nhigh mana & magic\nSpell: Fireball",90,130,22,6,10,C_BLUE},
    {"Archer","Swift ranged attacker\nwith critical hits\nSpell: Multi-Shot",110,70,16,9,15,C_GREEN},
    {"Healer","Support class\ncan restore HP\nSpell: Holy Light",100,110,10,10,9,C_PURPLE}
};

// ═══════════════════════════════════════════════════════════════════
//  MAIN
// ═══════════════════════════════════════════════════════════════════
int main() {
    SW = GetMonitorWidth;
    SH = GetMonitorHeight;
    InitWindow(SW, SH, "vRPG - Turn Based Adventure");
    SetTargetFPS(60);

    // Load backgrounds
    Texture2D texBattleBg  = LoadTexture("assets/backgrounds/battle_bg.png");
    Texture2D texCharSelBg = LoadTexture("assets/backgrounds/charselect_bg.png");

    // Load character/enemy sprites
    LoadCharTextures();

    Screen screen = Screen::TITLE;
    std::unique_ptr<Character> player;
    std::unique_ptr<GameWorld> world;
    BattleSystem battle;
    std::unique_ptr<Shop> shop;

    char playerName[32]="Hero"; int nameLen=4; bool nameFocus=false;
    std::string mapMsg; float mapMsgTimer=0.f;
    int invPage=0; static const int INV_PER_PAGE=8;
    float titleAnim=0.f, animTimer=0.f;

    // Battle animation state
    float playerAttackT=-1.f, enemyAttackT=-1.f;
    float playerHurtT=-1.f,   enemyHurtT=-1.f;
    float playerDeathT=-1.f,  enemyDeathT=-1.f;
    float spellT=-1.f;
    int   lastLogSize=0;
    bool  playerCasting=false;

    while(!WindowShouldClose()){
        float dt=GetFrameTime();
        if(mapMsgTimer>0) mapMsgTimer-=dt;
        titleAnim+=dt; animTimer+=dt;

        // Tick animation timers
        auto tickT=[&](float& t,float dur=0.7f){
            if(t>=0.f){t+=dt;if(t>dur)t=-1.f;}
        };
        tickT(playerAttackT); tickT(enemyAttackT);
        tickT(playerHurtT);   tickT(enemyHurtT);
        tickT(spellT,0.8f);
        if(playerDeathT>=0.f) playerDeathT+=dt;
        if(enemyDeathT >=0.f) enemyDeathT +=dt;

        BeginDrawing();
        ClearBackground(C_BG);

        // ═══════════════════════════════════════════════════════
        // TITLE SCREEN
        // ═══════════════════════════════════════════════════════
        if(screen==Screen::TITLE){
            // Animated starfield
            srand(42);
            for(int i=0;i<120;++i){
                int sx=rand()%SW, sy=rand()%SH;
                float a=0.3f+0.7f*sinf(titleAnim*1.5f+(float)(rand()%100)/16.f);
                DrawCircle(sx,sy,1,{255,255,255,(unsigned char)(a*180)});
            }

            // Title glow effect
            for(int g=5;g>0;g--)
                DrawText("vRPG",SW/2-MeasureText("vRPG",96)/2+g,138+g,96,
                         {230,160,40,(unsigned char)(35*g)});
            DrawText("vRPG",SW/2-MeasureText("vRPG",96)/2,138,96,C_ACCENT);
            DrawText("A Turn-Based Adventure",
                     SW/2-MeasureText("A Turn-Based Adventure",24)/2,248,24,C_SUBTEXT);
            DrawRectangle(SW/2-200,282,400,2,C_ACCENT);

            // Show hero previews on title
            float previewScale = 0.9f;
            int totalW = 4*90;
            int startPX = SW/2 - totalW/2 + 45;
            for(int i=0;i<4;i++){
                DrawCharacter(startPX+i*90, 420, i, 0, 0.f, titleAnim+i*0.8f, true, previewScale);
            }

            // Name input
            int bx2=SW/2-160;
            DrawText("Enter your name:",bx2,432,20,C_TEXT);
            Rectangle nb={(float)bx2,458,320,42};
            nameFocus=CheckCollisionPointRec(GetMousePosition(),nb);
            if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) nameFocus=CheckCollisionPointRec(GetMousePosition(),nb);
            DrawRectangleRec(nb,C_DARK);
            DrawRectangleLinesEx(nb,2,nameFocus?C_ACCENT:C_SUBTEXT);
            DrawText(playerName,bx2+10,468,22,C_TEXT);
            if(nameFocus){
                int k=GetCharPressed();
                while(k>0){
                    if(k>=32&&k<=125&&nameLen<31){playerName[nameLen++]=(char)k;playerName[nameLen]='\0';}
                    k=GetCharPressed();
                }
                if(IsKeyPressed(KEY_BACKSPACE)&&nameLen>0) playerName[--nameLen]='\0';
                if((int)(titleAnim*2)%2==0)
                    DrawText("_",bx2+10+MeasureText(playerName,22),468,22,C_ACCENT);
            }

            if(DrawButton(SW/2-130,518,260,52,"NEW GAME",C_PANEL)){
                if(nameLen==0){strcpy(playerName,"Hero");nameLen=4;}
                screen=Screen::CHAR_SELECT;
            }
            if(DrawButton(SW/2-130,582,260,52,"LOAD GAME",C_PANEL,SaveLoad::saveExists())){
                player=std::make_unique<Warrior>(playerName);
                world=std::make_unique<GameWorld>();
                SaveLoad::loadGame(player.get(),world.get());
                screen=Screen::MAP;
            }

            DrawText("Institute of Space and Technology",
                     SW/2-MeasureText("Institute of Space and Technology",14)/2,SH-28,14,C_SUBTEXT);

        // ═══════════════════════════════════════════════════════
        // CHARACTER SELECT
        // ═══════════════════════════════════════════════════════
        }else if(screen==Screen::CHAR_SELECT){
            if(texCharSelBg.id>0) DrawTexture(texCharSelBg,0,0,WHITE);
            else {
                // Gradient background fallback
                for(int row=0;row<SH;row++){
                    float t2=(float)row/SH;
                    DrawLine(0,row,SW,row,{(unsigned char)(10+t2*15),(unsigned char)(8+t2*10),(unsigned char)(25+t2*20),255});
                }
            }

            DrawText("Choose Your Class",
                     SW/2-MeasureText("Choose Your Class",36)/2,14,36,C_ACCENT);
            DrawRectangle(SW/2-220,58,440,2,C_ACCENT);

            int cardW=224, cardH=430, gap=14;
            int startX=(SW-(4*cardW+3*gap))/2;

            for(int i=0;i<4;++i){
                int cx=startX+i*(cardW+gap), cy=70;
                Rectangle r={(float)cx,(float)cy,(float)cardW,(float)cardH};
                bool hov=CheckCollisionPointRec(GetMousePosition(),r);

                // Card background
                DrawRectangle(cx,cy,cardW,cardH,{16,20,38,230});
                DrawRectangleLinesEx(r,hov?3:2,hov?C_ACCENT:classes[i].color);

                // Class name
                DrawText(classes[i].name,
                         cx+(cardW-MeasureText(classes[i].name,24))/2,cy+10,24,classes[i].color);
                DrawRectangle(cx+18,cy+40,cardW-36,2,classes[i].color);

                // Character sprite preview in card
                DrawCharacter(cx+cardW/2, cy+185, i, 0, 0.f, titleAnim+i*1.1f, true, 1.1f);

                // Stats bars
                int sy2=cy+210;
                auto ds=[&](const char* l,int v,int m,Color c){
                    DrawText(l,cx+10,sy2,14,C_SUBTEXT);
                    DrawRectangle(cx+50,sy2,cardW-62,11,C_DARK);
                    DrawRectangle(cx+50,sy2,(int)((cardW-62)*(float)v/m),11,c);
                    DrawRectangleLines(cx+50,sy2,cardW-62,11,C_SUBTEXT);
                    sy2+=22;
                };
                ds("HP  ",classes[i].hp,  200,C_RED);
                ds("MP  ",classes[i].mana,150,C_MANA);
                ds("ATK ",classes[i].atk,  30,C_ACCENT);
                ds("DEF ",classes[i].def,  20,C_GREEN);
                ds("SPD ",classes[i].spd,  20,C_BLUE);

                // Description text (multi-line)
                std::string desc=classes[i].desc;
                int ly=sy2+6; std::string ln;
                for(char ch:desc){
                    if(ch=='\n'){
                        DrawText(ln.c_str(),cx+(cardW-MeasureText(ln.c_str(),12))/2,ly,12,C_TEXT);
                        ly+=16; ln.clear();
                    } else ln+=ch;
                }
                if(!ln.empty())
                    DrawText(ln.c_str(),cx+(cardW-MeasureText(ln.c_str(),12))/2,ly,12,C_TEXT);

                // Select button
                if(DrawButton(cx+14,cy+cardH-46,cardW-28,36,"SELECT",classes[i].color)){
                    switch(i){
                        case 0: player=std::make_unique<Warrior>(playerName); break;
                        case 1: player=std::make_unique<Mage>(playerName);    break;
                        case 2: player=std::make_unique<Archer>(playerName);  break;
                        default:player=std::make_unique<Healer>(playerName);  break;
                    }
                    player->getInventory().addItem(std::make_shared<HealthPotion>());
                    player->getInventory().addItem(std::make_shared<HealthPotion>());
                    player->getInventory().addItem(std::make_shared<ManaPotion>());
                    world=std::make_unique<GameWorld>();
                    screen=Screen::MAP;
                }
            }
            if(DrawButton(14,SH-56,118,40,"< BACK",C_PANEL)) screen=Screen::TITLE;

        // ═══════════════════════════════════════════════════════
        // MAP SCREEN
        // ═══════════════════════════════════════════════════════
        }else if(screen==Screen::MAP){
            // Top bar
            DrawRectangle(0,0,SW,64,C_DARK);
            DrawText(("Stage "+std::to_string(world->getStage())).c_str(),14,16,28,C_ACCENT);

            int sx=210;
            DrawText(player->getName().c_str(),sx,5,22,C_TEXT);
            DrawText(("LVL "+std::to_string(player->getLevel())).c_str(),sx,29,18,C_ACCENT);
            DrawBar(sx+76,5,150,22,player->getHp(),player->getMaxHp(),C_RED,C_DARK);
            DrawBar(sx+76,31,150,22,player->getMana(),player->getMaxMana(),C_MANA,C_DARK);
            DrawText("HP",sx+48,7,18,C_SUBTEXT);
            DrawText("MP",sx+48,31,18,C_SUBTEXT);
            DrawText(("Gold: "+std::to_string(player->getGold())).c_str(),450,20,22,C_ACCENT);

            if(DrawButton(SW-288,10,140,44,"INVENTORY",C_PANEL)) screen=Screen::INVENTORY;
            if(DrawButton(SW-140,10,124,44,"SAVE",C_PANEL)){
                SaveLoad::saveGame(player.get(),world.get());
                mapMsg="Game Saved!"; mapMsgTimer=2.f;
            }

            // Grid map
            Map* map=world->getMap();
            int cellSize=90,marginX=(SW-map->getWidth()*cellSize)/2,marginY=74;

            for(int gy=0;gy<map->getHeight();++gy){
                for(int gx=0;gx<map->getWidth();++gx){
                    auto cell=map->getCell(gx,gy);
                    int ccx=marginX+gx*cellSize, ccy=marginY+gy*cellSize;
                    bool isP=(gx==map->getPlayerX()&&gy==map->getPlayerY());
                    Color bg=C_DARK,bd=C_PANEL;
                    if(cell) switch(cell->getType()){
                        case CellType::BATTLE:  bg={50,20,20,255}; bd=C_RED;    break;
                        case CellType::SHOP:    bg={20,40,20,255}; bd=C_GREEN;  break;
                        case CellType::SAVE:    bg={20,20,50,255}; bd=C_BLUE;   break;
                        case CellType::BLOCKED: bg={8,8,8,255};    bd=C_SUBTEXT;break;
                        case CellType::START:   bg={30,28,18,255}; bd=C_ACCENT; break;
                        case CellType::BOSS:    bg={40,8,40,255};  bd=C_PURPLE; break;
                        default: break;
                    }
                    DrawRectangle(ccx+2,ccy+2,cellSize-4,cellSize-4,bg);
                    DrawRectangleLines(ccx+2,ccy+2,cellSize-4,cellSize-4,bd);

                    if(cell&&!cell->isVisited()&&!isP)
                        DrawRectangle(ccx+2,ccy+2,cellSize-4,cellSize-4,{0,0,0,185});

                    if(isP){
                        // Show player sprite on map cell (small)
                        int pType2=0;
                        if(player){
                            std::string c=player->getClassName();
                            if(c=="Mage")pType2=1;
                            else if(c=="Archer")pType2=2;
                            else if(c=="Healer")pType2=3;
                        }
                        DrawCharacter(ccx+cellSize/2, ccy+cellSize-4, pType2, 0, 0.f, titleAnim, true, 0.52f);
                    } else if(cell&&cell->isVisited()){
                        std::string lbl=cell->getLabel();
                        Color lc=C_SUBTEXT;
                        switch(cell->getType()){
                            case CellType::BATTLE:case CellType::BOSS: lc=C_RED;    break;
                            case CellType::SHOP:                        lc=C_GREEN;  break;
                            case CellType::SAVE:                        lc=C_BLUE;   break;
                            case CellType::START:                       lc=C_ACCENT; break;
                            default: break;
                        }
                        DrawText(lbl.c_str(),
                                 ccx+(cellSize-MeasureText(lbl.c_str(),22))/2,
                                 ccy+(cellSize-22)/2,22,lc);
                    }
                }
            }

            // Movement buttons
            int btY=marginY+map->getHeight()*cellSize+10, btX=SW/2-55;
            auto hmv=[&](int dx,int dy){
                if(map->movePlayer(dx,dy)){
                    auto cell=map->getCell(map->getPlayerX(),map->getPlayerY());
                    if(!cell) return;
                    if(cell->getType()==CellType::BATTLE||cell->getType()==CellType::BOSS){
                        auto bc=std::dynamic_pointer_cast<BattleCell>(cell);
                        int tier=bc?bc->getEnemyTier():0;
                        std::unique_ptr<Enemy> en;
                        if(tier==2)      en=std::make_unique<Boss>();
                        else if(tier==1) en=std::make_unique<Dragon>();
                        else             en=std::make_unique<Goblin>();
                        battle.startBattle(player.get(),std::move(en));
                        lastLogSize=0;
                        playerAttackT=enemyAttackT=playerHurtT=enemyHurtT=spellT=-1.f;
                        playerDeathT=enemyDeathT=-1.f;
                        playerCasting=false;
                        screen=Screen::BATTLE;
                    } else if(cell->getType()==CellType::SHOP){
                        shop=std::make_unique<Shop>();
                        screen=Screen::SHOP_SCREEN;
                    } else if(cell->getType()==CellType::SAVE){
                        SaveLoad::saveGame(player.get(),world.get());
                        mapMsg="Game Saved!"; mapMsgTimer=2.f;
                    }
                } else {
                    mapMsg="Can't move there!"; mapMsgTimer=1.f;
                }
            };

            if(DrawButton(btX,      btY,   50,42,"^",C_PANEL))   hmv(0,-1);
            if(DrawButton(btX-60,   btY+50,50,42,"<",C_PANEL))   hmv(-1,0);
            if(DrawButton(btX,      btY+50,50,42,"v",C_PANEL))   hmv(0,1);
            if(DrawButton(btX+60,   btY+50,50,42,">",C_PANEL))   hmv(1,0);
            if(IsKeyPressed(KEY_W)||IsKeyPressed(KEY_UP))    hmv(0,-1);
            if(IsKeyPressed(KEY_S)||IsKeyPressed(KEY_DOWN))  hmv(0,1);
            if(IsKeyPressed(KEY_A)||IsKeyPressed(KEY_LEFT))  hmv(-1,0);
            if(IsKeyPressed(KEY_D)||IsKeyPressed(KEY_RIGHT)) hmv(1,0);

            // Legend panel
            int lgx=14, lgy=SH-185;
            DrawPanel(lgx,lgy,200,177);
            DrawText("LEGEND",lgx+8,lgy+8,18,C_ACCENT);
            DrawText("! - Battle", lgx+8,lgy+34, 16,C_RED);
            DrawText("$ - Shop",   lgx+8,lgy+56, 16,C_GREEN);
            DrawText("S - Save",   lgx+8,lgy+78, 16,C_BLUE);
            DrawText("B - Boss",   lgx+8,lgy+100,16,C_PURPLE);
            DrawText("# - Blocked",lgx+8,lgy+122,16,C_SUBTEXT);
            DrawText(". - Empty",  lgx+8,lgy+144,16,C_SUBTEXT);

            // Floating message
            if(mapMsgTimer>0){
                int mw=MeasureText(mapMsg.c_str(),22);
                DrawRectangle(SW/2-mw/2-16,SH/2-24,mw+32,48,C_DARK);
                DrawRectangleLines(SW/2-mw/2-16,SH/2-24,mw+32,48,C_ACCENT);
                DrawText(mapMsg.c_str(),SW/2-mw/2,SH/2-10,22,C_ACCENT);
            }

        // ═══════════════════════════════════════════════════════
        // BATTLE SCREEN
        // ═══════════════════════════════════════════════════════
        }else if(screen==Screen::BATTLE){
            Enemy* enemy=battle.getEnemy();
            const auto& logs=battle.getLog();

            // Detect new log entry → trigger animation
            if((int)logs.size()>lastLogSize){
                lastLogSize=(int)logs.size();
                if(!logs.empty()){
                    bool isP=logs.back().isPlayerAction;
                    const std::string& msg=logs.back().message;
                    if(isP){
                        bool isSpell = msg.find("casts")!=std::string::npos
                                    || msg.find("Strike")!=std::string::npos
                                    || msg.find("Shot")!=std::string::npos
                                    || msg.find("Light")!=std::string::npos;
                        if(isSpell){ spellT=0.f; playerCasting=true; }
                        else { playerCasting=false; }
                        playerAttackT=0.f;
                        enemyHurtT=0.f;
                        if(msg.find("defeated")!=std::string::npos) enemyDeathT=0.f;
                    } else {
                        enemyAttackT=0.f;
                        playerHurtT=0.f;
                        playerCasting=false;
                        if(battle.getState()==BattleState::DEFEAT) playerDeathT=0.f;
                    }
                }
            }

            // Determine character types
            int pType=0;
            if(player){
                std::string c=player->getClassName();
                if(c=="Mage")pType=1; else if(c=="Archer")pType=2; else if(c=="Healer")pType=3;
            }
            int eType=4;
            if(enemy){
                std::string e=enemy->getType();
                if(e=="Dragon")eType=5; else if(e=="Boss")eType=6;
            }

            // Background
            if(texBattleBg.id>0){
                DrawTexturePro(texBattleBg,
                    {0,0,(float)texBattleBg.width,(float)texBattleBg.height},
                    {0,0,(float)SW,(float)SH}, {0,0}, 0, WHITE);
            } else {
                // Fallback gradient background
                for(int row=0;row<SH;row++){
                    float t2=(float)row/SH;
                    DrawLine(0,row,SW,row,{(unsigned char)(14+t2*8),(unsigned char)(4+t2*4),(unsigned char)(24+t2*8),255});
                }
                // Ground
                DrawRectangle(0,490,SW,6,{65,42,22,255});
                DrawRectangle(0,496,SW,SH-496,{42,26,10,255});
                // Background rocks / mountains
                DrawTriangle({60,490},{240,310},{420,490},{16,14,30,255});
                DrawTriangle({280,490},{465,295},{650,490},{18,16,34,255});
                DrawTriangle({590,490},{770,308},{950,490},{16,14,30,255});
                // Moon
                DrawCircle(840,72,45,{255,245,200,255});
                DrawCircle(852,62,30,{14,12,28,255}); // crescent shadow
            }

            // ── Character states ──────────────────────────────
            int pState=0, eState=0;
            float pStateT=0.f, eStateT=0.f;

            if(playerAttackT>=0.f){ pState=playerCasting?4:1; pStateT=playerAttackT; }
            if(playerHurtT  >=0.f){ pState=2; pStateT=playerHurtT; }
            if(playerDeathT >=0.f){ pState=3; pStateT=playerDeathT; }

            if(enemyAttackT >=0.f){ eState=1; eStateT=enemyAttackT; }
            if(enemyHurtT   >=0.f){ eState=2; eStateT=enemyHurtT; }
            if(enemyDeathT  >=0.f){ eState=3; eStateT=enemyDeathT; }

            // ── Draw characters ───────────────────────────────
            int pCX=220, pCY=488;
            DrawCharacter(pCX, pCY, pType, pState, pStateT, animTimer, true, 1.55f);

            int eCX=770, eCY=488;
            float eScale=(eType==5||eType==6) ? 1.85f : (eType==4 ? 1.25f : 1.6f);
            DrawCharacter(eCX, eCY, eType, eState, eStateT, animTimer, false, eScale);

            // ── Spell effects ─────────────────────────────────
            if(spellT>=0.f)
                DrawSpellFX(pCX, pCY-80, eCX, eCY-80, pType, spellT);

            // ── HIT text ──────────────────────────────────────
            if(enemyHurtT>0.f && enemyHurtT<0.2f){
                float alpha=(0.2f-enemyHurtT)/0.2f;
                DrawText("HIT!",eCX-32,eCY-230,38,{255,(unsigned char)(80*alpha),
                         (unsigned char)(80*alpha),(unsigned char)(255)});
            }
            if(playerHurtT>0.f && playerHurtT<0.2f){
                DrawText("HIT!",pCX-32,pCY-230,38,C_RED);
            }

            // ── Name tags ─────────────────────────────────────
            if(player){
                std::string t=player->getName()+" ["+player->getClassName()+"]";
                DrawText(t.c_str(),pCX-MeasureText(t.c_str(),17)/2,pCY-265,17,C_TEXT);
            }
            if(enemy){
                std::string t=enemy->getName();
                DrawText(t.c_str(),eCX-MeasureText(t.c_str(),17)/2,eCY-285,17,C_RED);
            }

            // ── HUD top panel ─────────────────────────────────
            DrawRectangle(0,0,SW,152,{0,0,0,200});

            DrawPanel(12,6,398,138);
            if(player){
                DrawText(player->getName().c_str(),28,12,24,C_TEXT);
                DrawText(("LVL "+std::to_string(player->getLevel())).c_str(),240,12,22,C_ACCENT);
                DrawText(player->getClassName().c_str(),28,40,18,C_SUBTEXT);
                DrawText("HP",28,70,20,C_RED);
                DrawBar(66,70,308,24,player->getHp(),player->getMaxHp(),C_RED,C_DARK);
                DrawText("MP",28,100,20,C_MANA);
                DrawBar(66,100,308,24,player->getMana(),player->getMaxMana(),C_MANA,C_DARK);
            }

            if(enemy){
                DrawPanel(SW-412,6,398,138);
                DrawText(enemy->getName().c_str(),SW-396,12,24,C_TEXT);
                DrawText(("LVL "+std::to_string(enemy->getLevel())).c_str(),SW-182,12,22,C_RED);
                DrawText(enemy->getType().c_str(),SW-396,40,18,C_SUBTEXT);
                DrawText("HP",SW-396,70,20,C_RED);
                DrawBar(SW-358,70,312,24,enemy->getHp(),enemy->getMaxHp(),C_RED,C_DARK);
                DrawText(("ATK:"+std::to_string(enemy->getAttack())+
                          "  DEF:"+std::to_string(enemy->getDefense())).c_str(),
                         SW-396,106,17,C_TEXT);
            }
            DrawText(("Gold: "+std::to_string(player?player->getGold():0)).c_str(),
                     SW/2-60,58,22,C_ACCENT);

            // ── Battle log ────────────────────────────────────
            DrawRectangle(0,496,SW,108,{0,0,0,220});
            DrawRectangle(0,496,SW,3,C_ACCENT);
            DrawText("Battle Log",12,500,20,C_ACCENT);
            int ls2=(int)logs.size()-3; if(ls2<0) ls2=0;
            for(int li=ls2;li<(int)logs.size();++li)
                DrawText(logs[li].message.c_str(),12,524+(li-ls2)*28,18,
                         logs[li].isPlayerAction?C_TEXT:C_RED);

            // ── Action buttons ────────────────────────────────
            int abY=616;
            bool canAct=(battle.getState()==BattleState::PLAYER_TURN);
            bool hasItems=player&&!player->getInventory().isEmpty();

            if(DrawButton(SW/2-444,abY,202,52,"ATTACK",C_RED,canAct)){
                lastLogSize=0;
                auto s=battle.processAction(BattleAction::ATTACK);
                if(s==BattleState::VICTORY){enemyDeathT=0.f;screen=Screen::VICTORY;}
                if(s==BattleState::DEFEAT){playerDeathT=0.f;screen=Screen::GAME_OVER;}
            }

            std::string sl="SPELL";
            if(player){
                std::string c2=player->getClassName();
                if(c2=="Warrior") sl="PWR STRIKE";
                else if(c2=="Mage")   sl="FIREBALL";
                else if(c2=="Archer") sl="MULTI-SHOT";
                else if(c2=="Healer") sl="HOLY LIGHT";
            }
            if(DrawButton(SW/2-224,abY,202,52,sl.c_str(),C_MANA,canAct)){
                lastLogSize=0;
                auto s=battle.processAction(BattleAction::SPELL);
                if(s==BattleState::VICTORY){enemyDeathT=0.f;screen=Screen::VICTORY;}
                if(s==BattleState::DEFEAT){playerDeathT=0.f;screen=Screen::GAME_OVER;}
            }

            if(DrawButton(SW/2-4,abY,202,52,"USE ITEM",C_GREEN,canAct&&hasItems)){
                lastLogSize=0;
                auto s=battle.processAction(BattleAction::ITEM);
                if(s==BattleState::VICTORY){enemyDeathT=0.f;screen=Screen::VICTORY;}
                if(s==BattleState::DEFEAT){playerDeathT=0.f;screen=Screen::GAME_OVER;}
            }

            if(DrawButton(SW/2+216,abY,202,52,"RUN",C_PANEL,canAct)){
                lastLogSize=0;
                auto s=battle.processAction(BattleAction::RUN);
                if(s==BattleState::RAN_AWAY) screen=Screen::MAP;
                if(s==BattleState::DEFEAT){playerDeathT=0.f;screen=Screen::GAME_OVER;}
            }

            DrawText(canAct?">>> YOUR TURN <<<":"... Enemy Turn ...",
                     SW/2-MeasureText(">>> YOUR TURN <<<",22)/2,
                     abY-30,22,canAct?C_GREEN:C_RED);

        // ═══════════════════════════════════════════════════════
        // INVENTORY SCREEN
        // ═══════════════════════════════════════════════════════
        }else if(screen==Screen::INVENTORY){
            DrawText("INVENTORY",SW/2-MeasureText("INVENTORY",36)/2,16,36,C_ACCENT);
            DrawRectangle(0,62,SW,2,C_ACCENT);

            // Left sidebar — stats
            DrawPanel(14,76,240,384);
            DrawText(player->getName().c_str(),30,88,22,C_TEXT);
            DrawText(player->getClassName().c_str(),30,114,18,C_SUBTEXT);
            DrawText(("LVL: "+std::to_string(player->getLevel())).c_str(),30,138,18,C_ACCENT);
            DrawText(("HP:  "+std::to_string(player->getHp())+"/"+std::to_string(player->getMaxHp())).c_str(),30,162,18,C_RED);
            DrawText(("MP:  "+std::to_string(player->getMana())+"/"+std::to_string(player->getMaxMana())).c_str(),30,186,18,C_MANA);
            DrawText(("ATK: "+std::to_string(player->getAttack())).c_str(),30,210,18,C_TEXT);
            DrawText(("DEF: "+std::to_string(player->getDefense())).c_str(),30,234,18,C_TEXT);
            DrawText(("SPD: "+std::to_string(player->getSpeed())).c_str(),30,258,18,C_TEXT);
            DrawText(("Gold:"+std::to_string(player->getGold())).c_str(),30,282,18,C_ACCENT);
            DrawText(("EXP: "+std::to_string(player->getExperience())+"/"+
                     std::to_string(player->getExpToNextLevel())).c_str(),30,306,14,C_SUBTEXT);

            // Character preview in sidebar
            int invPType=0;
            std::string ipc=player->getClassName();
            if(ipc=="Mage")ipc="",invPType=1;
            else if(player->getClassName()=="Archer")invPType=2;
            else if(player->getClassName()=="Healer")invPType=3;
            DrawCharacter(134,454,invPType,0,0.f,animTimer,true,1.05f);

            // Equipped items
            DrawPanel(14,468,240,102);
            auto wep=player->getEquippedWeapon();
            auto arm=player->getEquippedArmor();
            DrawText("Equipped:",30,478,18,C_ACCENT);
            DrawText(wep?("Wpn: "+wep->getName()).c_str():"Wpn: None",30,500,16,C_TEXT);
            DrawText(arm?("Arm: "+arm->getName()).c_str():"Arm: None",30,522,16,C_TEXT);

            // Right panel — item list
            DrawPanel(260,76,SW-278,592);
            DrawText(("Items ("+std::to_string(player->getInventory().size())+"/"+
                     std::to_string(player->getInventory().getCapacity())+")").c_str(),
                     276,88,20,C_ACCENT);
            DrawRectangle(260,114,SW-278,2,C_ACCENT);

            auto& inv=player->getInventory();
            int vs=invPage*INV_PER_PAGE;
            int ve=std::min(vs+INV_PER_PAGE,(int)inv.size());

            if(inv.isEmpty())
                DrawText("No items in inventory.",276,140,20,C_SUBTEXT);

            for(int ii=vs;ii<ve;++ii){
                auto item=inv.getItem(ii);
                int iy=126+(ii-vs)*58;
                bool rh=CheckCollisionPointRec(GetMousePosition(),
                         Rectangle{262.f,(float)iy,(float)(SW-284),54.f});
                DrawRectangle(262,iy,SW-284,54,rh?C_DARK:C_BG);
                DrawRectangleLines(262,iy,SW-284,54,C_PANEL);

                Color tc=C_TEXT;
                if(item->getItemType()==ItemType::WEAPON) tc=C_ACCENT;
                else if(item->getItemType()==ItemType::ARMOR)  tc=C_BLUE;
                else if(item->getItemType()==ItemType::POTION) tc=C_GREEN;

                DrawText(item->getName().c_str(),278,iy+6,19,tc);
                DrawText(item->getDescription().c_str(),278,iy+30,15,C_SUBTEXT);
                DrawText(("+"+std::to_string(item->getStatBonus())).c_str(),SW-198,iy+18,18,tc);

                std::string al=(item->getItemType()==ItemType::WEAPON||
                                item->getItemType()==ItemType::ARMOR)?"EQUIP":"USE";
                if(DrawButton(SW-160,iy+8,102,38,al.c_str(),C_PANEL)){
                    try{
                        if(item->getItemType()==ItemType::WEAPON){
                            auto w=std::dynamic_pointer_cast<Weapon>(item);
                            if(w){player->equipWeapon(w);inv.removeItem(ii);}
                        } else if(item->getItemType()==ItemType::ARMOR){
                            auto a=std::dynamic_pointer_cast<Armor>(item);
                            if(a){player->equipArmor(a);inv.removeItem(ii);}
                        } else if(item->getItemType()==ItemType::POTION){
                            auto p=std::dynamic_pointer_cast<Potion>(item);
                            if(p){
                                if(p->getPotionClass()=="HealthPotion")
                                    player->heal(p->getRestoreAmount());
                                else
                                    player->setMana(player->getMana()+p->getRestoreAmount());
                                inv.removeItem(ii);
                            }
                        }
                    } catch(...) {}
                }
            }

            if(inv.size()>INV_PER_PAGE){
                if(DrawButton(SW/2-132,SH-66,102,42,"< PREV",C_PANEL,invPage>0)) invPage--;
                if(DrawButton(SW/2+30, SH-66,102,42,"NEXT >",C_PANEL,ve<(int)inv.size())) invPage++;
            }
            if(DrawButton(14,SH-66,144,46,"< BACK",C_PANEL)) screen=Screen::MAP;

        // ═══════════════════════════════════════════════════════
        // SHOP SCREEN
        // ═══════════════════════════════════════════════════════
        }else if(screen==Screen::SHOP_SCREEN){
            DrawText("THE WANDERER'S SHOP",
                     SW/2-MeasureText("THE WANDERER'S SHOP",32)/2,16,32,C_ACCENT);
            DrawRectangle(0,58,SW,2,C_ACCENT);

            DrawPanel(14,70,232,54);
            DrawText(("Gold: "+std::to_string(player->getGold())).c_str(),30,86,22,C_ACCENT);

            const auto& stk=shop->getStock();
            int col=0, row=0, cW=444, cH=82, cG=18;
            int sX=(SW-2*cW-cG)/2, sY=138;

            for(int si=0;si<(int)stk.size();++si){
                const auto& s=stk[si];
                int ccx=sX+col*(cW+cG), ccy=sY+row*(cH+8);
                DrawRectangle(ccx,ccy,cW,cH,C_PANEL);
                DrawRectangleLines(ccx,ccy,cW,cH,s.sold?C_DISABLED:C_PANEL);

                if(s.sold){
                    DrawText("SOLD",ccx+cW/2-MeasureText("SOLD",20)/2,ccy+28,20,C_SUBTEXT);
                } else {
                    Color tc=C_TEXT;
                    if(s.item->getItemType()==ItemType::WEAPON) tc=C_ACCENT;
                    else if(s.item->getItemType()==ItemType::ARMOR)  tc=C_BLUE;
                    else if(s.item->getItemType()==ItemType::POTION) tc=C_GREEN;
                    DrawText(s.item->getName().c_str(),ccx+12,ccy+10,19,tc);
                    DrawText(s.item->getDescription().c_str(),ccx+12,ccy+34,15,C_SUBTEXT);
                    DrawText((std::to_string(s.price)+" G").c_str(),ccx+cW-108,ccy+28,20,C_ACCENT);
                    if(DrawButton(ccx+cW-104,ccy+8,96,38,"BUY",C_GREEN,player->getGold()>=s.price))
                        shop->buyItem(si,player.get());
                }
                ++col; if(col>=2){col=0;++row;}
            }

            if(DrawButton(SW/2-86,SH-60,172,50,"LEAVE SHOP",C_PANEL)) screen=Screen::MAP;

        // ═══════════════════════════════════════════════════════
        // GAME OVER
        // ═══════════════════════════════════════════════════════
        }else if(screen==Screen::GAME_OVER){
            // Dark red background
            for(int row=0;row<SH;row++){
                float t2=(float)row/SH;
                DrawLine(0,row,SW,row,{(unsigned char)(12+t2*8),(unsigned char)(3+t2*2),(unsigned char)(3+t2*2),255});
            }

            // Dead player in center
            int goType=0;
            if(player){
                std::string c=player->getClassName();
                if(c=="Mage")goType=1; else if(c=="Archer")goType=2; else if(c=="Healer")goType=3;
            }
            DrawCharacter(SW/2, 430, goType, 3, 1.0f, animTimer, true, 2.0f);

            DrawText("GAME OVER",SW/2-MeasureText("GAME OVER",80)/2,170,80,C_RED);
            DrawText("Your journey ends here...",
                     SW/2-MeasureText("Your journey ends here...",26)/2,278,26,C_SUBTEXT);
            if(player){
                std::string info=player->getName()+"  |  LVL "+
                                 std::to_string(player->getLevel())+"  |  "+player->getClassName();
                DrawText(info.c_str(),SW/2-MeasureText(info.c_str(),20)/2,330,20,C_TEXT);
            }
            if(DrawButton(SW/2-148,400,296,58,"RETURN TO TITLE",C_PANEL)){
                player.reset(); world.reset(); battle.reset();
                playerDeathT=enemyDeathT=-1.f;
                screen=Screen::TITLE;
            }

        // ═══════════════════════════════════════════════════════
        // VICTORY
        // ═══════════════════════════════════════════════════════
        }else if(screen==Screen::VICTORY){
            // Green tint background
            for(int row=0;row<SH;row++){
                float t2=(float)row/SH;
                DrawLine(0,row,SW,row,{(unsigned char)(3+t2*5),(unsigned char)(12+t2*12),(unsigned char)(3+t2*5),255});
            }

            // Victorious hero
            int vicType=0;
            if(player){
                std::string c=player->getClassName();
                if(c=="Mage")vicType=1; else if(c=="Archer")vicType=2; else if(c=="Healer")vicType=3;
            }
            DrawCharacter(SW/2, 430, vicType, 1, 0.3f, animTimer, true, 2.0f);

            // Confetti
            for(int ci=0;ci<35;ci++){
                float ca=animTimer*1.5f+ci*0.6f;
                DrawCircle((int)(SW*0.1f+ci*26+sinf(ca)*30),
                           (int)(80+fmodf(animTimer*55+ci*22,420)),
                           5,{(unsigned char)(ci*7),(unsigned char)(200-ci*4),(unsigned char)(ci*5+30),210});
            }

            DrawText("VICTORY!",SW/2-MeasureText("VICTORY!",80)/2,150,80,C_GREEN);
            DrawText("The darkness has been vanquished!",
                     SW/2-MeasureText("The darkness has been vanquished!",26)/2,258,26,C_TEXT);
            if(player){
                std::string info=player->getName()+"  |  LVL "+std::to_string(player->getLevel())+
                                 "  |  Gold: "+std::to_string(player->getGold());
                DrawText(info.c_str(),SW/2-MeasureText(info.c_str(),22)/2,308,22,C_ACCENT);
            }
            if(DrawButton(SW/2-110,370,220,56,"CONTINUE",C_GREEN)){
                world->nextStage(); battle.reset();
                playerDeathT=enemyDeathT=-1.f;
                screen=Screen::MAP;
            }
            if(DrawButton(SW/2-110,440,220,56,"TITLE",C_PANEL)){
                player.reset(); world.reset(); battle.reset();
                playerDeathT=enemyDeathT=-1.f;
                screen=Screen::TITLE;
            }
        }

        EndDrawing();
    }

    UnloadTexture(texBattleBg);
    UnloadTexture(texCharSelBg);
    UnloadCharTextures();
    CloseWindow();
    return 0;
}