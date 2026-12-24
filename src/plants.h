#ifndef plants_h 
#define plants_h 
#include "raylib.h"
#include <stdbool.h>
#include "zombie_cutter.h"
#define SUNFLOWER_FRAME_DELAY 0.03f
#define PEA_FRAME_DELAY 0.1f
#define ROZE_FRAME_DELAY 0.1f
#define SUNFLOWER_FRAMES 13
#define ROZE_FRAMES 55 
#define SUNFLOWER_PRODUCE_DELAY 4.0f
#define PEA_FRAMES 8
#define max_plant 45 
#define max_bullet 50 
#define PEA_SHOOT_DELAY 1.0f
#define SUNFLOWER_COST 50 
#define FELFEL_COST 50 
#define PEA_COST 100 
#define CHOMPER_COST 150 
#define ROZE_COST 175 
#define POTATO_COST 50 
#define SUNFLOWER_COOLDOWN_TIME 5.0f
#define PEA_COOLDOWN_TIME 5.0f
#define CHOMPER_COOLDOWN_TIME 5.0f
#define ROZE_COOLDOWN_TIME 5.0f
#define POTATO_COOLDOWN_TIME 5.0f 
#define FELFEL_COOLDOWN_TIME 5.0f 
#define spawn_delay 3.0f
#define MAX_EXPLOSION 10
typedef enum {
    plant_none ,
    plant_sunflower ,
    PLANT_PEA , 
    PLANT_CHOMPER , 
    PLANT_ROZE , 
    PLANT_POTATO , 
    PLANT_FELEFEL
}plant_type; 
typedef enum {
    POTATO_GROWING,
    POTATO_ARMED
} potato_state;
typedef struct {
    bool active;
    Vector2 center;
    float radius;
    float timer;
} explosion;
explosion explosions[MAX_EXPLOSION];
typedef struct {
    Vector2 pos;
    int lane;
    int col ; 
    int frame;
    float frame_timer;
    float frame_counter;
    bool alive;
    plant_type type ; 
    float time_shooter ; 
    float sun_timer ; 
    int health ; 
    int max_health ; 
    float life_time ; 
    bool buff_active ; 
    bool fire_buff ; 
     float potato_timer ;
    int potato_state;
    float jalapeno_timer;
    bool  jalapeno_exploded;
    
}plant;
typedef struct {
    Vector2 pos ;
    float speed ; 
    int lane ; 
    bool active ; 
    bool on_fire ; 
}bullet; 
extern Texture2D felfel_tex ; 
extern bullet bull[max_bullet] ; 
extern plant plants[max_plant] ; 
extern plant_type selected_plant ; 
extern Texture2D sunflower_tex[SUNFLOWER_FRAMES] ; 
extern Texture2D pea_tex[PEA_FRAMES];
extern Texture2D roze_tex;
extern Texture2D potato_tex ;
extern Rectangle roze_frame[ROZE_FRAMES] ; 
extern Texture2D chomper_tex ; 
extern float sunflower_cooldown  ; 
extern float pea_cooldown ; 
extern float chomper_cooldown ; 
extern float roze_cooldown ; 
extern Texture2D fire_bullet_ex ; 
void load_plant_textures();
void update_plant_animation(plant *p,  float delay, int max_frames , float delta , int num_zomb ,zombie zombs[] );
void draw_sunflower(plant *p);
void draw_pea(plant *p) ; 
void plant_sun(int lane, int col);
void sunflower_card();
void pea_card() ;
void potato_card() ; 
void chomper_card() ; 
void select_plant() ; 
void plant_frame(float delta , int  num_zomb , zombie zombs[]);
void update_bullet(float delta ,int num_zomb ,  zombie zomb[]) ; 
void shoot_pea(plant *p) ; 
void plant_pea(int lane , int col) ; 
bool is_cell_occupied(int lane , int col) ; 
void update_cooldown(float delta) ; 
void plant_chomper(int lane , int col) ; 
void chomper_effect(int num_zomb , zombie zomb[]) ; 
void draw_chomper(plant *p) ; 
void draw_roze(plant *p) ; 
void plant_roze(int lane , int col) ; 
void roze_card() ;
void plant_potato(int lane , int col) ; 
void roze_effect(plant *p , float delta ) ; 
void remove_roze_effect(plant *p ) ; 
void explode_potato(plant *p, int num_zomb, zombie zombs[]) ;
void draw_explosions() ; 
void update_explosions(float delta) ; 
void create_explosion(Vector2 pos) ;
void draw_felfel(plant *p) ;  
void plant_felfel(int lane , int col) ;
void felfel_card() ; 
void jalapeno_kill_lane_all_safe(int lane,
                                int num_zomb, zombie zombs[],
                                int num_thinker, zombie thinker[]) ;
#endif