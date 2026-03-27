#pragma once


namespace enty
{
	namespace stats
	{
		enum CrStats
		{
			ATK = 0,
			DEF = 1,
			SPD,
			HP,
			M_HP,
			MANA,
			M_MANA,
			STMNA,
			M_STMNA,
			ADRNL,
			M_ADRNL,
			RGN,
			REDN_SHLD,
			STAT_END_COUNT
		};

		enum MiscPlrStats
		{
			HUGGED = 0,
			KISSED = 1,
			SLEPT,
			DIED,
			WON,
			LOST,
			MISC_END_COUNT
		};
	}

	namespace item
	{
		namespace equip
		{
			enum Armor
			{
				BASIC_ROBE,
				PANTS,
				SKIRT,
				MAID_OUTFIT,
			};

			namespace tools
			{
				enum Weapon
				{
					BASIC_STAFF,
					STAFF_OF_DOOM_AND_DESPAIR,
					WOODEN_SWORD,
				};

				enum SpellBook
				{
					ALBUS_DIARY,
					BOOK_OF_SOULS,
					DYING,
					ORION_PICTUREBOOK,
				};
			}

			enum Trinket
			{
				SHADOW_BRACELET,
				ECHO_CORDS,
				GOO_CHARM,
			};

			enum Item
			{
				SLIME_REMNANT,
				CORE_SIGIL,
				FALSE_LEAF,
				AMON_THE_WORLD_DESTROYER,
				FRIDGE,
				AMNESIA_FIGMENT,
				LOLPH_DUNDGREN,
			};
		};
	};

	struct PlrAttributes
	{
		std::array<mod_val, stats::CrStats::STAT_END_COUNT> core_plr_stats;
		std::array<mod_val, stats::MiscPlrStats::MISC_END_COUNT> misc_plr_stats;


	};

	class GlobalPlayer
	{
	private:
		static std::array<PlrAttributes, 2> players_info;
		static std::unordered_map<uint64_t, uint64_t> inventory;

	public:
		void init();
	};
};

