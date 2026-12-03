#pragma once
#include "Block.h"

class PillarBlock : public Block
{
public:
  PillarBlock(cyclone::Vector3 _pos) : Block(_pos) {}
  void ConfigurePhysics() override;
};
