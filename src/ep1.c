#include <stdio.h>
#include <stdbool.h>
#include "raylib.h"
#include "plants.h"
#include "zombie_cutter.h"
#include "background.h"
#include "sun.h"
#include "ep1.h"
int main(){
    printf("MAIN STARTED\n");
    game_state state = MENU;
    InitWindow(1000 , 600 , "EPISODE 1") ; 
    Color uicolor = (Color){190, 220, 170, 255};
    InitAudioDevice();  
    menu_upd_out() ; 
    ep_select_update_out() ; 
    episode_one_out() ; 
     episode_two_out() ;
     episode_three_out() ;
    episode_four_out() ; 
    while (!WindowShouldClose()){
        BeginDrawing() ;
        ClearBackground(RAYWHITE) ; 
        DrawRectangle(0 , 0 , 1000 , 100 , uicolor) ; 
        switch (state){
            case MENU :
            DrawTexture(background_menu , 0 , 0 , WHITE);
            menu_upd_in(&state) ; 
            break ; 
            case SELDECT_EP : 
            ep_select_update_in(&state) ; 
            break ; 
            case EP1 :
            episode_one_inside(&state) ; 
            break ;
            case EP2 :
            episode_two_inside(&state) ; 
            break ;
            case EP3 :
            episode_three_inside(&state) ; 
            break ; 
            case EP4 :
            episode_four_inside(&state) ; 
            break ; 
            case WIN : 
            ClearBackground(WHITE);
            draw_end_screen(&state , "YOU SURVIVED!",GREEN) ; 
            break ;
            case LOSE :
            ClearBackground(WHITE);
            draw_end_screen(&state , "THE ZOMBIES ATE\n   YOUR BRAINS!",RED) ; 
            break ;
        }  
        EndDrawing() ; 
    }
    UnloadTexture(grass);
    UnloadTexture(soil);
    UnloadTexture(stone);
    for (int  i = 0 ; i < zombie_frame ; i++ ) {
        UnloadTexture(zombie_tex[i]) ; 
    }
    UnloadTexture(thinker_flag) ; 
    UnloadTexture(roze_tex) ;
    UnloadTexture(chomper_tex) ; 
    UnloadTexture(background_menu) ; 
    StopMusicStream(bg_music);
    UnloadMusicStream(menu_music);
    UnloadMusicStream(bg_music);
    UnloadSound(win_music);
    UnloadSound(lose_music); 
    UnloadTexture(background_ep) ; 
    UnloadTexture(ep1_img) ; 
    UnloadTexture(ep2_img) ;
    UnloadTexture(ep3_img) ; 
    UnloadTexture(ep4_img) ;  
    CloseAudioDevice() ; 
    CloseWindow();
    
    return 0 ; 
}
/*cd D:\c\project\build
mingw32-make clean
mingw32-make

.\ep1.exe
*/
