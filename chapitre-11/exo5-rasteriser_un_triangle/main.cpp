#include <iostream>

int main(){
    long long largeur, hauteur;
    std::cin>>largeur>>hauteur;

    long long ax, ay, bx, by, cx, cy;
    std::cin>>ax>>ay;
    std::cin>>bx>>by;
    std::cin>>cx>>cy;

    long long pixels = 0;

    //Test du triangle plat.
    long long aire = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
    bool plat = (aire == 0);

    for(long long y = 0; y < hauteur; y++){
        for(long long x = 0; x < largeur; x++){
            bool dedans = false;
            if(!plat){
                //A -> B
                long long e0 = (bx - ax) * (y - ay) - (by - ay) * (x - ax);
                //B -> C
                long long e1 = (cx - bx) * (y - by) - (cy - by) * (x - bx);
                //C -> A
                long long e2 = (ax - cx) * (y - cy) - (ay - cy) * (x - cx);

                //meme signe partout, ou zero
                if((e0 >= 0 && e1 >= 0 && e2 >= 0) || (e0 <= 0 && e1 <= 0 && e2 <= 0)){
                    dedans = true;
                }
            }

            if(dedans){
                std::cout<<'#';
                pixels++;
            } else {
                std::cout<<'.';
            }
        }
        //On saute de ligne, sauf si hauteur = 0(la boucle ne tourne pas)
        if(hauteur > 0) std::cout<<std::endl;
    }

    std::cout<<"PIXELS "<<pixels<<"\n";

    return 0;
}