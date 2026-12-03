#include <iostream>
#include <vector>

int main(){
    int depart_pixel, vitesse_pixel;
    std::cin>>depart_pixel>>vitesse_pixel;

    int largeur_monde, depart_monde, vitesse_monde;
    std::cin>>largeur_monde>>depart_monde>>vitesse_monde;

    int k;
    std::cin>>k;
    std::vector<int> fenetres(k);
    if(k != 0){
    for(int i = 0; i < k; i++){
        std::cin>>fenetres[i];
    }
    }

    int tours_monde = 0;
    if(vitesse_monde > 0 && depart_monde < largeur_monde){
        int reste = largeur_monde - depart_monde;
        tours_monde = (reste + vitesse_monde -1) / vitesse_monde;
    }

    bool monde_constant = true, pixel_constant = true;
    int tourverif_mode = 0, tourverif_pixels = 0;
    for(int i = 0; i < k; i++){
        int tours_pixels = 0;
        if(!(vitesse_pixel <= 0) && !(depart_pixel > fenetres[i])){
            int reste = fenetres[i] - depart_pixel;
            tours_pixels = (reste + vitesse_pixel - 1 )/ vitesse_pixel;
        }

        std::cout<<tours_pixels<<" "<<tours_monde<<std::endl;

        if(i > 0){
            if(tours_pixels != tourverif_pixels) pixel_constant = false;
            if(tours_monde != tourverif_mode) monde_constant = false;
        }
        tourverif_pixels = tours_pixels;
        tourverif_mode = tours_monde;
    }

    if(pixel_constant) std::cout<<"PIXELS CONSTANT oui\n";
    else std::cout<<"PIXELS CONSTANT non\n";

    if(monde_constant) std::cout<<"MONDE CONSTANT oui\n";
    else std::cout<<"MONDE CONSTANT non\n";
    return 0;
}