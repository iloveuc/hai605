// test_couleur.cpp : Seuille une image en niveau de gris

#include <stdio.h>
#include <iostream>
#include <fstream>
#include "image_ppm.h"

using namespace std;

int main(int argc, char* argv[]){

  char cNomImgLue[250], cNomImgEcrite[250];
  int nH, nW, nTaille;
  
  if (argc != 3) 
     {
       printf("Usage: ImageIn.pgm ImageOut.txt \n"); 
       exit (1) ;
     }
   
   sscanf (argv[1],"%s",cNomImgLue) ;
   sscanf (argv[2],"%s",cNomImgEcrite);

   OCTET *ImgIn, *ImgOut;
   
   lire_nb_lignes_colonnes_image_pgm(cNomImgLue, &nH, &nW);
   nTaille = nH * nW;
  
   allocation_tableau(ImgIn, OCTET, nTaille);
   lire_image_pgm(cNomImgLue, ImgIn, nH * nW);
   allocation_tableau(ImgOut, OCTET, nTaille);
	 
	 int threshold = 0;
		float sum = 0;
    float sumB = 0;
    int q1 = 0;
    int q2 = 0;
    float var_max = 0;
   int Histo[256];
   for(int i; i < 256; i++){
      Histo[i] = 0;
   }

  //for(int g; g < 256; g++){
    for (int i=0; i < nH; i++){
      for (int j=0; j < nW; j++){
         /*if (ImgIn[i*nW+j] == g)*/ Histo[ImgIn[i*nW+j]]++; 
      }
    }
    //cout << g << " " << Histo[g] << endl;
  //}

	for(int i = 0; i < 256; i++){
		sum += i * Histo[i];
	}
	for(int t=0; t < 256; t++){
		q1 += Histo[t];
		if(q1 == 0){
			continue;
		}
		int N = nH * nW;
		q2 = N - q1;
		if(q2 == 0){
			break;
		}
		sumB += (float) (t * ((int) Histo[t]));
		float u1 = sumB/q1;
		float u2 = (sum - sumB)/q2;
		float sig = (float) q1 * (float) q2 * ((u1 - u2)*(u1 - u2));
		//cout << t << " " << q1 << " " << q2 << " " << u1 << " " << u2 << " " << sig << endl;
		if(sig>var_max){
			threshold = t;
			var_max = sig;
		}
	}

	  for (int i=0; i < nH; i++){
    for (int j=0; j < nW; j++){
       if (ImgIn[i*nW+j] > threshold) ImgOut[i*nW+j]= 255;
			 else ImgOut[i*nW+j] = 0; 
    }
  }

   ecrire_image_pgm(cNomImgEcrite, ImgOut,  nH, nW);
   free(ImgIn); free(ImgOut);

   return 0;
}
