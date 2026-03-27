#pragma once

// datatype used for all modifiers
typedef double mod_val;
	// How does one be transparent at birth

// Phenotype modifiers directly affect visible characteristics and behaviors
typedef enum PhenotypeModifierKey {
	// health modifiers
	MAX_HEALTH = 0,
	HEALTH = 1,
	PASSIVE_HEALTH_REGEN,
	ACTIVE_HEALTH_REGEN,

	// damage modifiers
	BITE_DAMAGE,
	LOW_ENERGY_DAMAGE,

	// energy modifiers
	MAX_ENERGY,
	ENERGY,
	ENERGY_DECLINE,
	ACTIVE_ENERGY_DECLINE,
	HEALTH_REGEN_ENERGY_USAGE,
	MOVEMENT_ENERGY_USAGE,

	// body color modifiers
	BODY_COLOR_R,
	BODY_COLOR_G,
	BODY_COLOR_B,
	BODY_COLOR_A,

	// speed modifiers
	MAX_SPEED_X,
	MAX_SPEED_Y,
	MAX_SPEED_Z,
	MOVEMENT_STABILITY_X,
	MOVEMENT_STABILITY_Y,
	MOVEMENT_STABILITY_Z,

	// acceleration modifiers
	MAX_ACCELERATION_X,
	MAX_ACCELERATION_Y,
	MAX_ACCELERATION_Z,

	PHEN_END_COUNT
} ptm_k;


typedef enum BehaviorSignals {
	WANDERING = 0,
	SEARCHING,
	HUNGRY,
	FULL,
	HUNTING,
	FLEEING,
	DEAD,
	ENEMY,
	PASSIVE,
	BEH_END_COUNT
} beh_sign;

struct enumToString {
	static std::map<beh_sign, std::string> signMap;

	static std::string signToString(beh_sign sign)
	{
		return signMap[sign];
	}
};

/*struct BaseModifiers {
	// maximum health of entity
	h_val maxHealth;
	// current health of entity
	h_val health;
	// health regeneration used when entity is passive, aka when resting etc
	h_val passiveHealthRegen;
	// health regeneration outside of a passive state
	h_val activeHealthRegen;

	// max energy of entity
	e_val maxEnergy;
	// current energy of entity
	e_val energy;
	// natural energy decline, tells how efficient entity is at using energy
	e_val energyDecline;
	// energy used when entity is actively moving, working etc
	e_val activeEnergyDecline;
};*/

typedef enum AlignmentModifier {
	MORALITY = 0,
	AUTHORITY,
	FEAR,
	ALIGN_END_COUNT
} align_mod;

/*struct BehaviorModifiers {
	float eatRadius;

	// damage given to victim when this entity bites it.
	h_val biteDamage;
	// health lost when at low energy, related to how efficient and dependent it is on energy;
	h_val energyLossDamage;

};*/

/*class ModifierComponent {
public:
	BaseModifiers modifiers;

	bool hasEnergy;

	ModifierComponent();
	ModifierComponent(BaseModifiers modifierValues);
	~ModifierComponent();

	[[nodiscard]] inline bool isDead() const { return modifiers.health <= 0.f; }

	inline void takeDamage(h_val damage) const;
	inline void addEnergy(e_val energy) const;
};*/

struct ModifierComponent {
	std::array<mod_val, ptm_k::PHEN_END_COUNT> phenotypes;
	std::array<mod_val, align_mod::ALIGN_END_COUNT> alignment;
	std::array<bool, beh_sign::BEH_END_COUNT> behavior_signals;

	bool hasEnergy;
	long id;
};

