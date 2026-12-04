#include "config.h"

const int WYS = 40;
const int SZE = 170;
const int RZMT = 3;
const int czerwony = 1;
const int zielony = 2;
const unsigned char kraw = 'L';
faza fazy[2]={
	{zielony, czerwony, 5},
	{czerwony, zielony, 5},
};
_pasy pasy = {1,1,1,1};
ruch_losowy losowy = {0, {0, 0, 0, 0}};

int pasy_kier(int kier) {
	switch(kier) {
		case POLNOC:   return pasy.polnoc;
		case POLUDNIE: return pasy.poludnie;
		case WSCHOD:   return pasy.wschod;
		case ZACHOD:   return pasy.zachod;
		default:       return 1;
	}
}
