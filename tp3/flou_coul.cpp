#include <stdio.h>
#include "image_ppm.h"
//using namespace std;

int main(int argc, char* argv[])
{
    char cNomImgLue[250], cNomImgEcrite[250];
    int nH, nW, nTaille;

    if (argc != 3)
    {
        printf("Usage: ImageIn.pgm ImageOut.pgm \n");
        exit (1) ;
    }

    sscanf (argv[1],"%s",cNomImgLue) ;
    sscanf (argv[2],"%s",cNomImgEcrite);

    OCTET *ImgIn, *ImgOut, *ImR, *ImG, *ImB, *ImROUT, *ImGOUT, *ImBOUT;

    lire_nb_lignes_colonnes_image_ppm(cNomImgLue, &nH, &nW);
    nTaille = nH * nW;

    int nTaille3 = nTaille * 3;
    allocation_tableau(ImgIn, OCTET, nTaille3);
    lire_image_ppm(cNomImgLue, ImgIn, nH * nW);
    allocation_tableau(ImgOut, OCTET, nTaille3);
    allocation_tableau(ImR, OCTET, nTaille);
    allocation_tableau(ImG, OCTET, nTaille);
    allocation_tableau(ImB, OCTET, nTaille);
    allocation_tableau(ImROUT, OCTET, nTaille);
    allocation_tableau(ImGOUT, OCTET, nTaille);
    allocation_tableau(ImBOUT, OCTET, nTaille);
    planR(ImR, ImgIn, nTaille);
    planV(ImG, ImgIn, nTaille);
    planB(ImB, ImgIn, nTaille);

    for(int i = 0; i < nH; i++){
        for(int j = 0; j < nW; j++){
          if(i-1 >= 0 && i+1 < nH && j-1 >= 0 && j+1 < nW){
            ImROUT[i*nW+j] = (ImR[i*nW+j] + ImR[(i+1)*nW+j] + ImR[(i-1)*nW+j]
              + ImR[i*nW+(j+1)] + ImR[i*nW+(j-1)] + ImR[(i+1)*nW+(j+1)] 
              + ImR[(i+1)*nW+(j-1)] + ImR[(i-1)*nW+(j+1)] + ImR[(i-1)*nW+(j-1)])/9;
          }
          else{
            ImROUT[i*nW+j] = ImR[i*nW+j];
          }
        }
      }
    for(int i = 0; i < nH; i++){
        for(int j = 0; j < nW; j++){
          if(i-1 >= 0 && i+1 < nH && j-1 >= 0 && j+1 < nW){
            ImGOUT[i*nW+j] = (ImG[i*nW+j] + ImG[(i+1)*nW+j] + ImG[(i-1)*nW+j]
              + ImG[i*nW+(j+1)] + ImG[i*nW+(j-1)] + ImG[(i+1)*nW+(j+1)] 
              + ImG[(i+1)*nW+(j-1)] + ImG[(i-1)*nW+(j+1)] + ImG[(i-1)*nW+(j-1)])/9;
          }
          else{
            ImGOUT[i*nW+j] = ImG[i*nW+j];
          }
        }
      }
      for(int i = 0; i < nH; i++){
        for(int j = 0; j < nW; j++){
          if(i-1 >= 0 && i+1 < nH && j-1 >= 0 && j+1 < nW){
            ImBOUT[i*nW+j] = (ImB[i*nW+j] + ImB[(i+1)*nW+j] + ImB[(i-1)*nW+j]
              + ImB[i*nW+(j+1)] + ImB[i*nW+(j-1)] + ImB[(i+1)*nW+(j+1)] 
              + ImB[(i+1)*nW+(j-1)] + ImB[(i-1)*nW+(j+1)] + ImB[(i-1)*nW+(j-1)])/9;
          }
          else{
            ImBOUT[i*nW+j] = ImB[i*nW+j];
          }
        }
      }
    for(int i = 0; i < nTaille3; i+=3){
        ImgOut[i] = ImROUT[i/3];
        ImgOut[i+1] = ImGOUT[i/3];
        ImgOut[i+2] = ImBOUT[i/3];
    }


    ecrire_image_ppm(cNomImgEcrite, ImgOut,  nH, nW);
    free(ImgIn); free(ImgOut);

    return 1;
}
