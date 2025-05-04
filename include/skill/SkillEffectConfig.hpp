#include "Skill.hpp"
#include "SkillPath.hpp"
#include "../globals.hpp"
#include <vector>

vector<SkillPath *> skillPaths;

inline void skillPathConfig()
{
    // ========== BERSERKER ==========
    Skill berserkerRage("Berserker Rage", 50, 0, 0, 1.0, nullptr);
    Skill ultimateRage("Ultimate Rage", 200, 0, 0, 1.0, nullptr);
    Skill recklessCharge("Reckless Charge", 200, 0, 0, 1.0, nullptr);
    Skill veryUltimateRage("Very Ultimate Rage", 500, 0, 0, 1.0, nullptr);
    Skill warCry("War Cry", 500, 0, 0, 1.0, nullptr);
    Skill roaringRage("Roaring Rage", 1000, 0, 0, 1.0, nullptr);

    // Create nodes
    SkillPathNode *berserkerRoot = new SkillPathNode(berserkerRage);
    SkillPathNode *ultimateRageNode = new SkillPathNode(ultimateRage);
    SkillPathNode *recklessChargeNode = new SkillPathNode(recklessCharge);
    SkillPathNode *veryUltimateRageNode = new SkillPathNode(veryUltimateRage);
    SkillPathNode *warCryNode = new SkillPathNode(warCry);
    SkillPathNode *roaringRageNode = new SkillPathNode(roaringRage);
    berserkerRoot->addChild(ultimateRageNode);
    berserkerRoot->addChild(recklessChargeNode);
    ultimateRageNode->addChild(veryUltimateRageNode);
    recklessChargeNode->addChild(warCryNode);
    veryUltimateRageNode->addChild(roaringRageNode);
    warCryNode->addChild(roaringRageNode);

    SkillPath *berserkerPath = new SkillPath(berserkerRoot);
    skillPaths.push_back(berserkerPath);

    // ========== FIGHTER ==========
    Skill secondWind("Second Wind", 50, 0, 0, 1.0, nullptr);
    Skill ironBody("Iron Body", 150, 0, 0, 1.0, nullptr);
    Skill counterStrike("Counter Strike", 150, 0, 0, 1.0, nullptr);
    Skill braveHeart("Brave Heart", 300, 0, 0, 1.0, nullptr);
    Skill heroicStand("Heroic Stand", 500, 0, 0, 1.0, nullptr);

    SkillPathNode *fighterRoot = new SkillPathNode(secondWind);
    SkillPathNode *ironBodyNode = new SkillPathNode(ironBody);
    SkillPathNode *counterStrikeNode = new SkillPathNode(counterStrike);
    SkillPathNode *braveHeartNode = new SkillPathNode(braveHeart);
    SkillPathNode *heroicStandNode = new SkillPathNode(heroicStand);

    fighterRoot->addChild(ironBodyNode);
    fighterRoot->addChild(counterStrikeNode);
    ironBodyNode->addChild(braveHeartNode);
    counterStrikeNode->addChild(braveHeartNode);
    braveHeartNode->addChild(heroicStandNode);

    SkillPath *fighterPath = new SkillPath(fighterRoot);
    skillPaths.push_back(fighterPath);

    // ========== MAGE ==========
    Skill magicDamage("Magic Damage", 50, 0, 0, 1.0, nullptr);
    Skill flameBurst("Flame Burst", 150, 0, 0, 1.0, nullptr);
    Skill frostBolt("Frost Bolt", 150, 0, 0, 1.0, nullptr);
    Skill pyroblast("Pyroblast", 300, 0, 0, 1.0, nullptr);
    Skill blizzard("Blizzard", 300, 0, 0, 1.0, nullptr);
    Skill arcaneComet("Arcane Comet", 500, 0, 0, 1.0, nullptr);

    SkillPathNode *mageRoot = new SkillPathNode(magicDamage);
    SkillPathNode *flameBurstNode = new SkillPathNode(flameBurst);
    SkillPathNode *frostBoltNode = new SkillPathNode(frostBolt);
    SkillPathNode *pyroblastNode = new SkillPathNode(pyroblast);
    SkillPathNode *blizzardNode = new SkillPathNode(blizzard);
    SkillPathNode *arcaneCometNode = new SkillPathNode(arcaneComet);

    mageRoot->addChild(flameBurstNode);
    mageRoot->addChild(frostBoltNode);
    flameBurstNode->addChild(pyroblastNode);
    frostBoltNode->addChild(blizzardNode);
    pyroblastNode->addChild(arcaneCometNode);
    blizzardNode->addChild(arcaneCometNode);

    SkillPath *magePath = new SkillPath(mageRoot);
    skillPaths.push_back(magePath);

    // ========== NECROMANCER ==========
    Skill lifeSteal("Life Steal", 50, 0, 0, 1.0, nullptr);
    Skill summonGhoul("Summon Ghoul", 150, 0, 0, 1.0, nullptr);
    Skill bonePrison("Bone Prison", 150, 0, 0, 1.0, nullptr);
    Skill deathAura("Death Aura", 300, 0, 0, 1.0, nullptr);
    Skill soulHarvest("Soul Harvest", 300, 0, 0, 1.0, nullptr);
    Skill apocalypseRise("Apocalypse Rise", 500, 0, 0, 1.0, nullptr);

    SkillPathNode *necroRoot = new SkillPathNode(lifeSteal);
    SkillPathNode *summonGhoulNode = new SkillPathNode(summonGhoul);
    SkillPathNode *bonePrisonNode = new SkillPathNode(bonePrison);
    SkillPathNode *deathAuraNode = new SkillPathNode(deathAura);
    SkillPathNode *soulHarvestNode = new SkillPathNode(soulHarvest);
    SkillPathNode *apocalypseRiseNode = new SkillPathNode(apocalypseRise);

    necroRoot->addChild(summonGhoulNode);
    necroRoot->addChild(bonePrisonNode);
    summonGhoulNode->addChild(deathAuraNode);
    bonePrisonNode->addChild(soulHarvestNode);
    deathAuraNode->addChild(apocalypseRiseNode);
    soulHarvestNode->addChild(apocalypseRiseNode);

    SkillPath *necromancerPath = new SkillPath(necroRoot);
    skillPaths.push_back(necromancerPath);
}
