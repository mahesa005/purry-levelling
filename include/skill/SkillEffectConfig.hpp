#include "Skill.hpp"
#include "SkillPath.hpp"
#include "../globals.hpp"
#include <vector>

vector<SkillPath *> skillPaths;

inline void skillPathConfig()
{
    // ========== BERSERKER ==========
    Skill berserkerRage("Berserker Rage", 50, 3, 0, 1.0, nullptr);         // Level 1
    Skill ultimateRage("Ultimate Rage", 200, 6, 0, 1.0, nullptr);          // Level 2
    Skill recklessCharge("Reckless Charge", 200, 6, 0, 1.0, nullptr);      // Level 2
    Skill veryUltimateRage("Very Ultimate Rage", 500, 9, 0, 1.0, nullptr); // Level 3
    Skill warCry("War Cry", 500, 9, 0, 1.0, nullptr);                      // Level 3
    Skill roaringRage("Roaring Rage", 1000, 12, 0, 1.0, nullptr);          // Level 4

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

    skillPaths.push_back(new SkillPath(berserkerRoot));

    // ========== FIGHTER ==========
    Skill secondWind("Second Wind", 50, 3, 0, 1.0, nullptr);        // Level 1
    Skill ironBody("Iron Body", 150, 6, 0, 1.0, nullptr);           // Level 2
    Skill counterStrike("Counter Strike", 150, 6, 0, 1.0, nullptr); // Level 2
    Skill braveHeart("Brave Heart", 300, 9, 0, 1.0, nullptr);       // Level 3
    Skill heroicStand("Heroic Stand", 500, 12, 0, 1.0, nullptr);    // Level 4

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

    skillPaths.push_back(new SkillPath(fighterRoot));

    // ========== MAGE ==========
    Skill magicDamage("Magic Damage", 50, 3, 0, 1.0, nullptr);   // Level 1
    Skill flameBurst("Flame Burst", 150, 6, 0, 1.0, nullptr);    // Level 2
    Skill frostBolt("Frost Bolt", 150, 6, 0, 1.0, nullptr);      // Level 2
    Skill pyroblast("Pyroblast", 300, 9, 0, 1.0, nullptr);       // Level 3
    Skill blizzard("Blizzard", 300, 9, 0, 1.0, nullptr);         // Level 3
    Skill arcaneComet("Arcane Comet", 500, 12, 0, 1.0, nullptr); // Level 4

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

    skillPaths.push_back(new SkillPath(mageRoot));

    // ========== NECROMANCER ==========
    Skill lifeSteal("Life Steal", 50, 3, 0, 1.0, nullptr);             // Level 1
    Skill summonGhoul("Summon Ghoul", 150, 6, 0, 1.0, nullptr);        // Level 2
    Skill bonePrison("Bone Prison", 150, 6, 0, 1.0, nullptr);          // Level 2
    Skill deathAura("Death Aura", 300, 9, 0, 1.0, nullptr);            // Level 3
    Skill soulHarvest("Soul Harvest", 300, 9, 0, 1.0, nullptr);        // Level 3
    Skill apocalypseRise("Apocalypse Rise", 500, 12, 0, 1.0, nullptr); // Level 4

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

    skillPaths.push_back(new SkillPath(necroRoot));
}
