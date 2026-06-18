//
// items.h
//

#pragma once

void InitItemsManager(void);
ObjNode* CreateCyclorama(void); // has object id 1998
Boolean AddTree(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 10
Boolean AddFinishLine(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 1999
Boolean AddEasterHead(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 100
// 100-ish are for stone or otherwise larger object types
// low numbered ids are for generic-use or global 'objects'
Boolean AddPillar(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 11
Boolean AddPylon(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 101
Boolean AddBoat(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 102
Boolean AddStatue(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 103
Boolean AddSphinx(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 104


Boolean AddSign(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 2

Boolean AddRock(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 3
// 30s are for jungle-related-ish object types
Boolean AddBrontoNeck(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 30
Boolean AddRockOverhang(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 31
Boolean AddVine(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 32
Boolean AddRickshaw(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 33
Boolean AddAztecHead(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 34
Boolean AddCastleTower(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 40
Boolean AddHouse(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 41
Boolean AddWell(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 42

Boolean AddVolcano(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 35
Boolean AddClock(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 50

Boolean AddStoneHenge(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 51
Boolean AddColiseum(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 57

Boolean AddStump(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 60
Boolean AddBaracade(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 61
Boolean AddVikingFlag(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 62
Boolean AddTorchPot(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 63
Boolean AddClam(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 70
Boolean AddVikingGong(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 64
Boolean AddWeaponsRack(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 65

Boolean AddFlagPole(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 35

Boolean PrimePolarBear(long splineNum, SplineItemType *itemPtr); // 3001

Boolean AddFlower(TerrainItemEntryType *itemPtr, long  x, long z); // has object id 4

Boolean PrimeViking(long splineNum, SplineItemType *itemPtr); // 3002
