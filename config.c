#include "config.h"

const int WYS = 40;
const int SZE = 170;
const int RZMT = 3;
const int czerwony = 1;
const int zielony = 2;
const unsigned char kraw = 'L';
struct faza fazy[4]={
	{zielony, czerwony, 50},
	{czerwony, czerwony, 20},
	{czerwony, zielony, 50},
	{czerwony, czerwony, 20}	
};
struct _pasy pasy = {1,1,1,1};
