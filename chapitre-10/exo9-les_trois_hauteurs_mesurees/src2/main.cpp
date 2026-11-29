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

using namespace nkentseu;


int nkmain(const NkEntryState &etat) {
    
    //FENETRE
    NkWindowConfig config;
    config.centered = true;
    config.height = 600;
    config.height = 1000;
    config.resizable = true;
    config.bgColor = 0xFFFF00FF;
    
    NkWindow fenetre(config);
    if(!(fenetre.IsValid())){return 1;}
    
    //Creation de la cible du dessin
    NkContextDesc description;
    #if defined(NKENTSEU_PLATFORM_WINDOWS) 
        description.api = NkGraphicsApi::NK_GFX_API_DX11;
    #else
        description.api = NkGraphicsApi::NK_GFX_API_OPENGLES
    #endif

    renderer::NkRenderWindow cible(fenetre, description);
    
    bool continuer = 1;
    NkEventSystem &evenements = NkEvents();
    //S'abonner a la fermeture
    evenements.AddEventCallback<NkWindowCloseEvent>([&](NkWindowCloseEvent *){
        continuer = false;
    });
    
    //dimensionn et positions de la balle
    math::NkVec2f position(116.f, 156.f);
    const float32 pas = 15.f;
    const float32 pasPhysique = 1.f / 60.f;
    const float32 rayon = 45.f;
    
    //suivre une modification de l'image
    evenements.AddEventCallback<NkWindowResizeEvent>([&](NkWindowResizeEvent *e) {
        if(e -> GetWidth() > 0 && e -> GetHeight() > 0){
            cible.OnResize(e -> GetWidth(), e -> GetHeight());
        }
    });
    
    NkClock horloge;
    float32 accumulateur = 0.f;
    
    int compteur = 0;
    //Boucle du dessin
    while(continuer && fenetre.IsOpen()){
        evenements.PollEvents();

        const NkClock::NkTime &temps = horloge.Tick();
        float32 dt = temps.delta;
        accumulateur += dt;
        
        //On vide l'accumulateur
        while(accumulateur >= pasPhysique){
            position.x += pas;
            accumulateur -= pasPhysique;
        }
        
        //garder le cercle dans la zone visible
    const math::NkVec2u tailleFenetre = cible.GetSize();
    if(position.x < 0.f) position.x = 0.f;
    if(position.y < 0.f) position.y = 0.f;
    if(position.x > (float32)tailleFenetre.x - rayon) position.x = 116.f;
    if(position.y > (float32)tailleFenetre.y - rayon) position.y = 116.f;

    //Et hop! On dessine!
        cible.Clear(renderer::NkColor2D{23, 40, 59, 255});
        renderer::NkIRenderer2D &dessin = *cible.GetRenderer();
        renderer::NkColor2D couleur{242, 80, 89, 255};
        if(compteur % 10 == 0){
        dessin.DrawFilledCircle(position, rayon, couleur);
        }
        cible.Display();
        compteur++;
    }
    
    fenetre.Close();
    return 0;
    }