#include <stdio.h>
#include <iostream>
#include "image_ppm.h"
using namespace std;

int main(int argc, char* argv[]){

  char cNomImgLue[250], cNomImgEcrite[250];
  int nH, nW, nTaille, nbS;
  
  if (argc < 4) 
     {
       printf("Usage: ImageIn.pgm ImageOut.pgm nbSeuils, Seuil1, ..., Seuiln \n"); 
       exit (1) ;
     }
   
   sscanf (argv[1],"%s",cNomImgLue) ;
   sscanf (argv[2],"%s",cNomImgEcrite);
	 sscanf(argv[3], "%d", &nbS);
   /*sscanf (argv[3],"%d",&S1);
   sscanf (argv[4],"%d",&S2);
   sscanf (argv[5],"%d",&S3);*/

	 int tabS[nbS];
	 int j = 0;
	 for(int i = 4; i < 4+nbS; i++){
		 //cout << "here, j: " << j << " i: " << i << " " << argv[i] << endl;
		 tabS[j] = atoi(argv[i]);
		 j++;
	 }

   OCTET *ImgIn, *ImgOut;
   
   lire_nb_lignes_colonnes_image_pgm(cNomImgLue, &nH, &nW);
   nTaille = nH * nW;
  
   allocation_tableau(ImgIn, OCTET, nTaille);
   lire_image_pgm(cNomImgLue, ImgIn, nH * nW);
   allocation_tableau(ImgOut, OCTET, nTaille);
	
   //   for (int i=0; i < nTaille; i++)
   // {
   //  if ( ImgIn[i] < S) ImgOut[i]=0; else ImgOut[i]=255;
   //  }

	int arrSize = sizeof(tabS)/sizeof(tabS[0]);
  for (int i=0; i < nH; i++){
    for (int j=0; j < nW; j++){

			if (ImgIn[i*nW+j] < tabS[0]) ImgOut[i*nW+j]=0; 

			for(int i = 0; i < arrSize-1; i++){
		 		if (ImgIn[i*nW+j] > tabS[i] &&  ImgIn[i*nW+j] < tabS[i+1]) ImgOut[i*nW+j]= (tabS[i] + tabS[i+1])/2; 
	 		}

       if (ImgIn[i*nW+j] < tabS[arrSize-1]) ImgOut[i*nW+j]=255;
    }
  }



   ecrire_image_pgm(cNomImgEcrite, ImgOut,  nH, nW);
   free(ImgIn); free(ImgOut);

   return 1;
}
