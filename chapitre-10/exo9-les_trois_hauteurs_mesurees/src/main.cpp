#include "NKWindow/NKMain.h"              // nkmain, NkEntryState, NkAppData
#include "NKWindow/Core/NkWindow.h"          // NkWindow
#include "NKWindow/Core/NkWindowConfig.h" // NkWindowConfig
#include "NKEvent/NkWindowEvent.h"          // NkWindowCloseEvent
#include "NKTime/NkClock.h"                  // NkClock::Sleep
#include "NKLogger/NkLog.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Core/NkIRenderer2D.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKMath/NKMath.h"
#include "NKCanvas/Core/NkContextDesc.h"

enum class ModeDeplacement{
    Evenement,
    Etat,
    Axe  
};


using namespace nkentseu;

// au nom du processus. Cette fonction est appelée AVANT nkmain.
static void ConfigurerApplication(NkAppData &donnees) {
    donnees.appName = "PremiereFenetre";
}
NK_REGISTER_ENTRY_APPDATA_UPDATER(ConfigurerApplication)

int nkmain(const NkEntryState &etat) {

    // 1) Décrire la fenêtre.
    NkWindowConfig config;
    config.title = "";
    config.width = 960;
    config.height = 540;
    config.centered = true;      // au milieu de l'écran
    config.resizable = true;  // l'utilisateur peut tirer sur les bords
    config.bgColor = 0x172638FF; 
    //
    NkWindow fenetre(config);
    if (!fenetre.IsValid()) {
        logger.Error("[Etape1] La fenêtre n'a pas pu être créée.");
        return 1;
       }
       
    NkContextDesc description;
    #if defined(NKENTSEU_PLATFORM_WINDOWS) 
        description.api = NkGraphicsApi::NK_GFX_API_DX11;
    #else
        description.api = NkGraphicsApi::NK_GFX_API_OPENGLES
    #endif
    
    renderer::NkRenderWindow cible(fenetre, description);

    // 3) S'abonner à la fermeture : la croix, Alt+F4, ou le système qui ferme l'application.
    bool continuer = true;
    NkEventSystem &evenements = NkEvents();
    evenements.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *) {
        logger.Info("[Etape1] Fermeture demandée.");
        continuer = false;
       });
       
    //Dessin du carre et positionnement
    const float32 tailleCarre = 40.f;
    const float32 pas = 5.f;
    const float32 pasPhysique = 1.f / 60.f;
    
    math::NkVec2f position{460.f, 250.f} ;
    ModeDeplacement mode = ModeDeplacement::Evenement;
    
    //variable servant a mesurer le chemin parcouru pendant un essai
    float32 distanceEvenement = 0.f;
    float32 distanceEtat = 0.f;
    float distanceAxe = 0.f;
    
    auto DeplacementParEvenement = [&](NkKey touche){
        if(mode != ModeDeplacement::Evenement){return;}
        
        if(touche == NkKey::NK_RIGHT){
            position.x += pas;
            distanceEvenement += pas;
        } else if(touche == NkKey::NK_LEFT){
            position.x -= pas;
            distanceEvenement += pas;
        } else if(touche == NkKey::NK_DOWN){
            position.y += pas;
            distanceEvenement += pas;
        }
    };
    
    evenements.AddEventCallback<NkKeyPressEvent>([&](NkKeyPressEvent *e){
        const NkKey touche = e -> GetKey();
        
        if(touche == NkKey::NK_W){
            mode = ModeDeplacement::Evenement;
        } else if(touche == NkKey::NK_F2){
            mode = ModeDeplacement::Etat;
        } else if(touche == NkKey::NK_Q){
            mode = ModeDeplacement::Axe;
        } else if(touche == NkKey::NK_R){
            position = {460.f, 250.f};
            distanceEvenement = 0.f;
            distanceEtat = 0.f;
            distanceAxe = 0.f;
        }
        DeplacementParEvenement(touche);
    });
    
    
    //Suivre le redimensionnement...
    
    evenements.AddEventCallback<NkWindowResizeEvent>([&](NkWindowResizeEvent *e) {
        if(e -> GetWidth() > 0 && e -> GetHeight() > 0){
            cible.OnResize(e -> GetWidth(), e -> GetHeight());
        }
    });
    
    NkClock horloge;
    float32 accumulateur = 0.f;
    
    while(continuer && fenetre.IsOpen()){
        evenements.PollEvents();
        
        const NkClock::NkTime &temps = horloge.Tick();
        float32 dt = temps.delta;
        accumulateur += dt;
        
        //pas physique
        while(accumulateur >= pasPhysique){
            if(mode == ModeDeplacement::Etat){
                if(NkInput.IsKeyDown(NkKey::NK_RIGHT)){
                    position.x += pas;
                    distanceEtat += pas;
                }
                if(NkInput.IsKeyDown(NkKey::NK_LEFT)){
                    position.x -= pas;
                    distanceEtat += pas;
                }
                if(NkInput.IsKeyDown(NkKey::NK_UP)){
                    position.y -= pas;
                    distanceEtat += pas;
                }
                if(NkInput.IsKeyDown(NkKey::NK_DOWN)){
                    position.y += pas;
                    distanceEtat += pas;
                }
            }
            
            if(mode == ModeDeplacement::Axe){
                math::NkVec2f direction{0.f, 0.f};
                
                if(NkInput.IsKeyDown(NkKey::NK_RIGHT)){
                   direction.x -= 1.f;
           }
               if(NkInput.IsKeyDown(NkKey::NK_LEFT)){
                   direction.x += 1.f;
           }
               if(NkInput.IsKeyDown(NkKey::NK_UP)){
                   direction.y -= 1.f;
           }
               if(NkInput.IsKeyDown(NkKey::NK_DOWN)){
                   direction.y += 1.f;
           }       
           
           if(direction.x != 0.f || direction.y != 0.f){
               const float32 longueur = math::NkSqrt(direction.x * direction.x + direction.y * direction.y);
               
               direction.x /= longueur;
               direction.y /= longueur;
               
               position.x += direction.x * pas;
               position.y += direction.y * pas;
               distanceAxe += pas;
           }
            }
            accumulateur -= pasPhysique;
        }
        //garder le carre dans la zone visible
        
        const math::NkVec2u tailleFenetre = cible.GetSize();
        if(position.x < 0.f) position.x = 0.f;
        if(position.y < 0.f) position.y = 0.f;
        if(position.x > (float32)tailleFenetre.x - tailleCarre) position.x = (float32)tailleFenetre.x - tailleCarre;
        if(position.y > (float32)tailleFenetre.y - tailleCarre) position.y = (float32)tailleFenetre.y - tailleCarre;
     
        cible.Clear(renderer::NkColor2D{23, 40, 59, 255});
        renderer::NkIRenderer2D &dessin = *cible.GetRenderer();
        renderer::NkColor2D couleur{242, 169, 59, 255};
        if(mode == ModeDeplacement::Etat){
            couleur = renderer::NkColor2D{90, 160, 240, 255};
        } else if(mode == ModeDeplacement::Axe){
            couleur = renderer::NkColor2D{90, 160, 240, 255};
        }
        dessin.DrawFilledRect({position.x, position.y, tailleCarre, tailleCarre}, couleur);
        cible.Display();
    }
    
    
    fenetre.Close();
    return 0;
    }