#include "NKCanvas/App/NkCanvasApp.h"
#include "NKCanvas/Renderer/Shapes/NkCircleShape.h"
#include "NKCanvas/Renderer/Shapes/NkRectangleShape.h"
#include "NKCanvas/Renderer/Shapes/NkLineShape.h"
#include "NKWindow/NKMain.h"

using namespace nkentseu;
using namespace nkentseu::renderer;

    class Application : public NkCanvasApp{
        public :
            Application(){
                Config().title = "ani-1071";
                Config().width = 800;
                Config().height = 600;             
            }
        protected : 
            bool OnInit() override {
                return true;
            }
            void OnRender(NkRenderWindow &target) override {
                target.Clear(NkColor2D::White);
                NkCircleShape cercle(40.f);
                cercle.SetFillColor(NkColor2D::Yellow);
                cercle.SetPosition(100.f, 100.f);
                
                NkRectangleShape rectangle({150.f, 80.f});
                rectangle.SetPosition(300.f, 100.f);
                rectangle.SetFillColor(NkColor2D::Red);
                
                NkLineShape ligne({100.f, 300.f}, {500.f, 400.f}, 4.f);
                ligne.SetFillColor(NkColor2D::Black);
                
                target.Draw(cercle);
                target.Draw(rectangle);
                target.Draw(ligne);
                
                target.Display();
            }
    };
    
     int nkmain(const NkEntryState &etat)   {
    
    return NkCanvasApp::Run<Application>(etat);
    }