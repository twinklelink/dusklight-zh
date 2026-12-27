#include "ImGuiSaveEditor.hpp"

#include "ImGuiConsole.hpp"
#include "ImGuiEventFlags.hpp"

#include "d/actor/d_a_player.h"
#include "d/d_com_inf_game.h"
#include "d/d_item_data.h"
#include "d/d_meter2_info.h"
#include "d/d_save.h"

#include <fmt/format.h>
#include <imgui.h>

#include <map>

namespace dusk {
    enum ItemType {
        ITEMTYPE_DEFAULT_e,
        ITEMTYPE_EQUIP_e,
    };

    struct itemInfo {
        std::string m_name;
        u8 m_type = ITEMTYPE_DEFAULT_e;
    };

    std::map<int, itemInfo> itemMap = {
        { dItemNo_HEART_e, {"心"} },
        { dItemNo_GREEN_RUPEE_e, {"绿色卢比"} },
        { dItemNo_BLUE_RUPEE_e, {"蓝色卢比"} },
        { dItemNo_YELLOW_RUPEE_e, {"黄色卢比"} },
        { dItemNo_RED_RUPEE_e, {"红色卢比"} },
        { dItemNo_PURPLE_RUPEE_e, {"紫色卢比"} },
        { dItemNo_ORANGE_RUPEE_e, {"橙色卢比"} },
        { dItemNo_SILVER_RUPEE_e, {"银色卢比"} },
        { dItemNo_S_MAGIC_e, {"小魔法"} },
        { dItemNo_L_MAGIC_e, {"大魔法"} },
        { dItemNo_BOMB_5_e, {"炸弹（5）"} },
        { dItemNo_BOMB_10_e, {"炸弹（10）"} },
        { dItemNo_BOMB_20_e, {"炸弹（20）"} },
        { dItemNo_BOMB_30_e, {"炸弹（30）"} },
        { dItemNo_ARROW_10_e, {"箭（10）"} },
        { dItemNo_ARROW_20_e, {"箭（20）"} },
        { dItemNo_ARROW_30_e, {"箭（30）"} },
        { dItemNo_ARROW_1_e, {"箭（1）"} },
        { dItemNo_PACHINKO_SHOT_e, {"南瓜种子"} },
        { dItemNo_NOENTRY_19_e, {"保留"} },
        { dItemNo_NOENTRY_20_e, {"保留"} },
        { dItemNo_NOENTRY_21_e, {"保留"} },
        { dItemNo_WATER_BOMB_5_e, {"水球炸弹（5）"} },
        { dItemNo_WATER_BOMB_10_e, {"水球炸弹（10）"} },
        { dItemNo_WATER_BOMB_20_e, {"水球炸弹（20）"} },
        { dItemNo_WATER_BOMB_30_e, {"水球炸弹（30）"} },
        { dItemNo_BOMB_INSECT_5_e, {"落花炸弹（5）"} },
        { dItemNo_BOMB_INSECT_10_e, {"落花炸弹（10）"} },
        { dItemNo_BOMB_INSECT_20_e, {"落花炸弹（20）"} },
        { dItemNo_BOMB_INSECT_30_e, {"落花炸弹（30）"} },
        { dItemNo_RECOVERY_FAILY_e, {"妖精"} },
        { dItemNo_TRIPLE_HEART_e, {"三颗心"} },
        { dItemNo_SMALL_KEY_e, {"小钥匙"} },
        { dItemNo_KAKERA_HEART_e, {"心之碎片"} },
        { dItemNo_UTAWA_HEART_e, {"心之容器"} },
        { dItemNo_MAP_e, {"迷宫地图"} },
        { dItemNo_COMPUS_e, {"罗盘"} },
        { dItemNo_DUNGEON_EXIT_e, {"欧库欧（首次）", ITEMTYPE_EQUIP_e} },
        { dItemNo_BOSS_KEY_e, {"首领钥匙"} },
        { dItemNo_DUNGEON_BACK_e, {"小欧库欧", ITEMTYPE_EQUIP_e} },
        { dItemNo_SWORD_e, {"奥顿剑"} },
        { dItemNo_MASTER_SWORD_e, {"大师剑"} },
        { dItemNo_WOOD_SHIELD_e, {"木盾"} },
        { dItemNo_SHIELD_e, {"奥顿盾"} },
        { dItemNo_HYLIA_SHIELD_e, {"海利亚盾"} },
        { dItemNo_TKS_LETTER_e, {"欧库欧的笔记", ITEMTYPE_EQUIP_e} },
        { dItemNo_WEAR_CASUAL_e, {"奥顿服装"} },
        { dItemNo_WEAR_KOKIRI_e, {"勇者服装"} },
        { dItemNo_ARMOR_e, {"魔法护甲"} },
        { dItemNo_WEAR_ZORA_e, {"卓拉护甲"} },
        { dItemNo_SHADOW_CRYSTAL_e, {"影之水晶"} },
        { dItemNo_DUNGEON_EXIT_2_e, {"欧库欧", ITEMTYPE_EQUIP_e} },
        { dItemNo_WALLET_LV1_e, {"钱包"} },
        { dItemNo_WALLET_LV2_e, {"大钱包"} },
        { dItemNo_WALLET_LV3_e, {"巨型钱包"} },
        { dItemNo_NOENTRY_55_e, {"保留"} },
        { dItemNo_NOENTRY_56_e, {"保留"} },
        { dItemNo_NOENTRY_57_e, {"保留"} },
        { dItemNo_NOENTRY_58_e, {"保留"} },
        { dItemNo_NOENTRY_59_e, {"保留"} },
        { dItemNo_NOENTRY_60_e, {"保留"} },
        { dItemNo_ZORAS_JEWEL_e, {"珊瑚耳环", ITEMTYPE_EQUIP_e} },
        { dItemNo_HAWK_EYE_e, {"鹰眼", ITEMTYPE_EQUIP_e} },
        { dItemNo_WOOD_STICK_e, {"木剑"} },
        { dItemNo_BOOMERANG_e, {"疾风回旋镖", ITEMTYPE_EQUIP_e} },
        { dItemNo_SPINNER_e, {"旋转棒", ITEMTYPE_EQUIP_e} },
        { dItemNo_IRONBALL_e, {"铁球链", ITEMTYPE_EQUIP_e} },
        { dItemNo_BOW_e, {"勇者之弓", ITEMTYPE_EQUIP_e} },
        { dItemNo_HOOKSHOT_e, {"钩爪", ITEMTYPE_EQUIP_e} },
        { dItemNo_HVY_BOOTS_e, {"铁靴", ITEMTYPE_EQUIP_e} },
        { dItemNo_COPY_ROD_e, {"支配之杖", ITEMTYPE_EQUIP_e} },
        { dItemNo_W_HOOKSHOT_e, {"双钩爪", ITEMTYPE_EQUIP_e} },
        { dItemNo_KANTERA_e, {"提灯", ITEMTYPE_EQUIP_e} },
        { dItemNo_LIGHT_SWORD_e, {"光之剑"} },
        { dItemNo_FISHING_ROD_1_e, {"钓竿", ITEMTYPE_EQUIP_e} },
        { dItemNo_PACHINKO_e, {"弹弓", ITEMTYPE_EQUIP_e} },
        { dItemNo_COPY_ROD_2_e, {"支配之杖（未充能）"} },
        { dItemNo_NOENTRY_77_e, {"保留"} },
        { dItemNo_NOENTRY_78_e, {"保留"} },
        { dItemNo_BOMB_BAG_LV2_e, {"巨型炸弹袋"} },
        { dItemNo_BOMB_BAG_LV1_e, {"空炸弹袋", ITEMTYPE_EQUIP_e} },
        { dItemNo_BOMB_IN_BAG_e, {"炸弹袋"} },
        { dItemNo_NOENTRY_82_e, {"保留"} },
        { dItemNo_LIGHT_ARROW_e, {"光箭"} },
        { dItemNo_ARROW_LV1_e, {"箭袋"} },
        { dItemNo_ARROW_LV2_e, {"大箭袋"} },
        { dItemNo_ARROW_LV3_e, {"巨型箭袋"} },
        { dItemNo_NOENTRY_87_e, {"保留"} },
        { dItemNo_LURE_ROD_e, {"钓竿（拟饵）"} },
        { dItemNo_BOMB_ARROW_e, {"炸弹箭"} },
        { dItemNo_HAWK_ARROW_e, {"鹰箭"} },
        { dItemNo_BEE_ROD_e, {"钓竿（蜂幼虫）", ITEMTYPE_EQUIP_e} },
        { dItemNo_JEWEL_ROD_e, {"钓竿（耳环）", ITEMTYPE_EQUIP_e} },
        { dItemNo_WORM_ROD_e, {"钓竿（虫子）", ITEMTYPE_EQUIP_e} },
        { dItemNo_JEWEL_BEE_ROD_e, {"钓竿（耳环＋蜂幼虫）", ITEMTYPE_EQUIP_e} },
        { dItemNo_JEWEL_WORM_ROD_e, {"钓竿（耳环＋虫子）", ITEMTYPE_EQUIP_e} },
        { dItemNo_EMPTY_BOTTLE_e, {"空瓶", ITEMTYPE_EQUIP_e} },
        { dItemNo_RED_BOTTLE_e, {"红色药水", ITEMTYPE_EQUIP_e} },
        { dItemNo_GREEN_BOTTLE_e, {"绿色药水", ITEMTYPE_EQUIP_e} },
        { dItemNo_BLUE_BOTTLE_e, {"蓝色药水", ITEMTYPE_EQUIP_e} },
        { dItemNo_MILK_BOTTLE_e, {"牛奶瓶", ITEMTYPE_EQUIP_e} },
        { dItemNo_HALF_MILK_BOTTLE_e, {"半瓶牛奶", ITEMTYPE_EQUIP_e} },
        { dItemNo_OIL_BOTTLE_e, {"灯油", ITEMTYPE_EQUIP_e} },
        { dItemNo_WATER_BOTTLE_e, {"水瓶", ITEMTYPE_EQUIP_e} },
        { dItemNo_OIL_BOTTLE_2_e, {"灯油（舀取）"} },
        { dItemNo_RED_BOTTLE_2_e, {"红色药水（舀取）"} },
        { dItemNo_UGLY_SOUP_e, {"难吃浓汤", ITEMTYPE_EQUIP_e} },
        { dItemNo_HOT_SPRING_e, {"温泉水", ITEMTYPE_EQUIP_e} },
        { dItemNo_FAIRY_e, {"妖精", ITEMTYPE_EQUIP_e} },
        { dItemNo_HOT_SPRING_2_e, {"温泉水（商店）"} },
        { dItemNo_OIL2_e, {"灯油补充（舀取）"} },
        { dItemNo_OIL_e, {"灯油补充（商店）"} },
        { dItemNo_NORMAL_BOMB_e, {"炸弹", ITEMTYPE_EQUIP_e} },
        { dItemNo_WATER_BOMB_e, {"水球炸弹", ITEMTYPE_EQUIP_e} },
        { dItemNo_POKE_BOMB_e, {"落花炸弹", ITEMTYPE_EQUIP_e} },
        { dItemNo_FAIRY_DROP_e, {"大妖精之泪", ITEMTYPE_EQUIP_e} },
        { dItemNo_WORM_e, {"虫子", ITEMTYPE_EQUIP_e} },
        { dItemNo_DROP_BOTTLE_e, {"大妖精之泪（乔凡尼）"} },
        { dItemNo_BEE_CHILD_e, {"蜂幼虫", ITEMTYPE_EQUIP_e} },
        { dItemNo_CHUCHU_RARE_e, {"稀有史莱姆果冻", ITEMTYPE_EQUIP_e} },
        { dItemNo_CHUCHU_RED_e, {"红色史莱姆果冻", ITEMTYPE_EQUIP_e} },
        { dItemNo_CHUCHU_BLUE_e, {"蓝色史莱姆果冻", ITEMTYPE_EQUIP_e} },
        { dItemNo_CHUCHU_GREEN_e, {"绿色史莱姆果冻", ITEMTYPE_EQUIP_e} },
        { dItemNo_CHUCHU_YELLOW_e, {"黄色史莱姆果冻", ITEMTYPE_EQUIP_e} },
        { dItemNo_CHUCHU_PURPLE_e, {"紫色史莱姆果冻", ITEMTYPE_EQUIP_e} },
        { dItemNo_LV1_SOUP_e, {"普通浓汤", ITEMTYPE_EQUIP_e} },
        { dItemNo_LV2_SOUP_e, {"美味浓汤", ITEMTYPE_EQUIP_e} },
        { dItemNo_LV3_SOUP_e, {"上等浓汤", ITEMTYPE_EQUIP_e} },
        { dItemNo_LETTER_e, {"雷纳多的信", ITEMTYPE_EQUIP_e} },
        { dItemNo_BILL_e, {"货单", ITEMTYPE_EQUIP_e} },
        { dItemNo_WOOD_STATUE_e, {"木雕像", ITEMTYPE_EQUIP_e} },
        { dItemNo_IRIAS_PENDANT_e, {"伊莉亚的护身符", ITEMTYPE_EQUIP_e} },
        { dItemNo_HORSE_FLUTE_e, {"马哨", ITEMTYPE_EQUIP_e} },
        { dItemNo_NOENTRY_133_e, {"保留"} },
        { dItemNo_NOENTRY_134_e, {"保留"} },
        { dItemNo_NOENTRY_135_e, {"保留"} },
        { dItemNo_NOENTRY_136_e, {"保留"} },
        { dItemNo_NOENTRY_137_e, {"保留"} },
        { dItemNo_NOENTRY_138_e, {"保留"} },
        { dItemNo_NOENTRY_139_e, {"保留"} },
        { dItemNo_NOENTRY_140_e, {"保留"} },
        { dItemNo_NOENTRY_141_e, {"保留"} },
        { dItemNo_NOENTRY_142_e, {"保留"} },
        { dItemNo_NOENTRY_143_e, {"保留"} },
        { dItemNo_RAFRELS_MEMO_e, {"奥鲁的备忘", ITEMTYPE_EQUIP_e} },
        { dItemNo_ASHS_SCRIBBLING_e, {"亚希的素描", ITEMTYPE_EQUIP_e} },
        { dItemNo_NOENTRY_146_e, {"保留"} },
        { dItemNo_NOENTRY_147_e, {"保留"} },
        { dItemNo_NOENTRY_148_e, {"保留"} },
        { dItemNo_NOENTRY_149_e, {"保留"} },
        { dItemNo_NOENTRY_150_e, {"保留"} },
        { dItemNo_NOENTRY_151_e, {"保留"} },
        { dItemNo_NOENTRY_152_e, {"保留"} },
        { dItemNo_NOENTRY_153_e, {"保留"} },
        { dItemNo_NOENTRY_154_e, {"保留"} },
        { dItemNo_NOENTRY_155_e, {"保留"} },
        { dItemNo_CHUCHU_YELLOW2_e, {"灯油补充（黄色史莱姆）"} },
        { dItemNo_OIL_BOTTLE3_e, {"灯油（科洛）"} },
        { dItemNo_SHOP_BEE_CHILD_e, {"蜂幼虫（商店）"} },
        { dItemNo_CHUCHU_BLACK_e, {"黑色史莱姆果冻", ITEMTYPE_EQUIP_e} },
        { dItemNo_LIGHT_DROP_e, {"光之泪"} },
        { dItemNo_DROP_CONTAINER_e, {"光之容器（法隆）"} },
        { dItemNo_DROP_CONTAINER02_e, {"光之容器（艾尔丁）"} },
        { dItemNo_DROP_CONTAINER03_e, {"光之容器（拉奈鲁）"} },
        { dItemNo_FILLED_CONTAINER_e, {"光之容器（已满）"} },
        { dItemNo_MIRROR_PIECE_2_e, {"镜之碎片（雪顶废墟）"} },
        { dItemNo_MIRROR_PIECE_3_e, {"镜之碎片（时之神殿）"} },
        { dItemNo_MIRROR_PIECE_4_e, {"镜之碎片（天空之城）"} },
        { dItemNo_NOENTRY_168_e, {"保留"} },
        { dItemNo_NOENTRY_169_e, {"保留"} },
        { dItemNo_NOENTRY_170_e, {"保留"} },
        { dItemNo_NOENTRY_171_e, {"保留"} },
        { dItemNo_NOENTRY_172_e, {"保留"} },
        { dItemNo_NOENTRY_173_e, {"保留"} },
        { dItemNo_NOENTRY_174_e, {"保留"} },
        { dItemNo_NOENTRY_175_e, {"保留"} },
        { dItemNo_SMELL_YELIA_POUCH_e, {"伊莉亚的气味"} },
        { dItemNo_SMELL_PUMPKIN_e, {"南瓜的气味"} },
        { dItemNo_SMELL_POH_e, {"波伊的气味"} },
        { dItemNo_SMELL_FISH_e, {"臭鱼的气味"} },
        { dItemNo_SMELL_CHILDREN_e, {"少年的气味"} },
        { dItemNo_SMELL_MEDICINE_e, {"药的气味"} },
        { dItemNo_NOENTRY_182_e, {"保留"} },
        { dItemNo_NOENTRY_183_e, {"保留"} },
        { dItemNo_NOENTRY_184_e, {"保留"} },
        { dItemNo_NOENTRY_185_e, {"保留"} },
        { dItemNo_NOENTRY_186_e, {"保留"} },
        { dItemNo_NOENTRY_187_e, {"保留"} },
        { dItemNo_NOENTRY_188_e, {"保留"} },
        { dItemNo_NOENTRY_189_e, {"保留"} },
        { dItemNo_NOENTRY_190_e, {"保留"} },
        { dItemNo_NOENTRY_191_e, {"保留"} },
        { dItemNo_M_BEETLE_e, {"甲虫（雄）"} },
        { dItemNo_F_BEETLE_e, {"甲虫（雌）"} },
        { dItemNo_M_BUTTERFLY_e, {"蝴蝶（雄）"} },
        { dItemNo_F_BUTTERFLY_e, {"蝴蝶（雌）"} },
        { dItemNo_M_STAG_BEETLE_e, {"锹形虫（雄）"} },
        { dItemNo_F_STAG_BEETLE_e, {"锹形虫（雌）"} },
        { dItemNo_M_GRASSHOPPER_e, {"蝗虫（雄）"} },
        { dItemNo_F_GRASSHOPPER_e, {"蝗虫（雌）"} },
        { dItemNo_M_NANAFUSHI_e, {"竹节虫（雄）"} },
        { dItemNo_F_NANAFUSHI_e, {"竹节虫（雌）"} },
        { dItemNo_M_DANGOMUSHI_e, {"潮虫（雄）"} },
        { dItemNo_F_DANGOMUSHI_e, {"潮虫（雌）"} },
        { dItemNo_M_MANTIS_e, {"螳螂（雄）"} },
        { dItemNo_F_MANTIS_e, {"螳螂（雌）"} },
        { dItemNo_M_LADYBUG_e, {"瓢虫（雄）"} },
        { dItemNo_F_LADYBUG_e, {"瓢虫（雌）"} },
        { dItemNo_M_SNAIL_e, {"蜗牛（雄）"} },
        { dItemNo_F_SNAIL_e, {"蜗牛（雌）"} },
        { dItemNo_M_DRAGONFLY_e, {"蜻蜓（雄）"} },
        { dItemNo_F_DRAGONFLY_e, {"蜻蜓（雌）"} },
        { dItemNo_M_ANT_e, {"蚂蚁（雄）"} },
        { dItemNo_F_ANT_e, {"蚂蚁（雌）"} },
        { dItemNo_M_MAYFLY_e, {"蜉蝣（雄）"} },
        { dItemNo_F_MAYFLY_e, {"蜉蝣（雌）"} },
        { dItemNo_NOENTRY_216_e, {"保留"} },
        { dItemNo_NOENTRY_217_e, {"保留"} },
        { dItemNo_NOENTRY_218_e, {"保留"} },
        { dItemNo_NOENTRY_219_e, {"保留"} },
        { dItemNo_NOENTRY_220_e, {"保留"} },
        { dItemNo_NOENTRY_221_e, {"保留"} },
        { dItemNo_NOENTRY_222_e, {"保留"} },
        { dItemNo_NOENTRY_223_e, {"保留"} },
        { dItemNo_POU_SPIRIT_e, {"波伊之魂"} },
        { dItemNo_NOENTRY_225_e, {"保留"} },
        { dItemNo_NOENTRY_226_e, {"保留"} },
        { dItemNo_NOENTRY_227_e, {"保留"} },
        { dItemNo_NOENTRY_228_e, {"保留"} },
        { dItemNo_NOENTRY_229_e, {"保留"} },
        { dItemNo_NOENTRY_230_e, {"保留"} },
        { dItemNo_NOENTRY_231_e, {"保留"} },
        { dItemNo_NOENTRY_232_e, {"保留"} },
        { dItemNo_ANCIENT_DOCUMENT_e, {"古代天空之书", ITEMTYPE_EQUIP_e} },
        { dItemNo_AIR_LETTER_e, {"古代天空之书（未完成）", ITEMTYPE_EQUIP_e} },
        { dItemNo_ANCIENT_DOCUMENT2_e, {"古代天空之书（已完成）", ITEMTYPE_EQUIP_e} },
        { dItemNo_LV7_DUNGEON_EXIT_e, {"欧库欧（天空之城）"} },
        { dItemNo_LINKS_SAVINGS_e, {"紫色卢比（林克的存款）"} },
        { dItemNo_SMALL_KEY2_e, {"小钥匙（法隆北门）"} },
        { dItemNo_POU_FIRE1_e, {"波伊之灯 1"} },
        { dItemNo_POU_FIRE2_e, {"波伊之灯 2"} },
        { dItemNo_POU_FIRE3_e, {"波伊之灯 3"} },
        { dItemNo_POU_FIRE4_e, {"波伊之灯 4"} },
        { dItemNo_BOSSRIDER_KEY_e, {"海拉尔平原钥匙"} },
        { dItemNo_TOMATO_PUREE_e, {"奥顿南瓜", ITEMTYPE_EQUIP_e} },
        { dItemNo_TASTE_e, {"奥顿山羊奶酪", ITEMTYPE_EQUIP_e} },
        { dItemNo_LV5_BOSS_KEY_e, {"卧室钥匙"} },
        { dItemNo_SURFBOARD_e, {"冲浪叶"} },
        { dItemNo_KANTERA2_e, {"提灯（取回）"} },
        { dItemNo_L2_KEY_PIECES1_e, {"钥匙碎片（1）"} },
        { dItemNo_L2_KEY_PIECES2_e, {"钥匙碎片（2）"} },
        { dItemNo_L2_KEY_PIECES3_e, {"钥匙碎片（3）"} },
        { dItemNo_KEY_OF_CARAVAN_e, {"布尔布林营地钥匙"} },
        { dItemNo_LV2_BOSS_KEY_e, {"鼓隆矿坑首领钥匙"} },
        { dItemNo_KEY_OF_FILONE_e, {"法隆南门钥匙"} },
        { dItemNo_NONE_e, {"无"} },
    };

    static constexpr int BUG_SPECIES_COUNT = 12;

    static const u8 sBugItemIds[BUG_SPECIES_COUNT * 2] = {
        dItemNo_M_ANT_e,         dItemNo_F_ANT_e,
        dItemNo_M_MAYFLY_e,      dItemNo_F_MAYFLY_e,
        dItemNo_M_BEETLE_e,      dItemNo_F_BEETLE_e,
        dItemNo_M_MANTIS_e,      dItemNo_F_MANTIS_e,
        dItemNo_M_STAG_BEETLE_e, dItemNo_F_STAG_BEETLE_e,
        dItemNo_M_DANGOMUSHI_e,  dItemNo_F_DANGOMUSHI_e,
        dItemNo_M_BUTTERFLY_e,   dItemNo_F_BUTTERFLY_e,
        dItemNo_M_LADYBUG_e,     dItemNo_F_LADYBUG_e,
        dItemNo_M_SNAIL_e,       dItemNo_F_SNAIL_e,
        dItemNo_M_NANAFUSHI_e,   dItemNo_F_NANAFUSHI_e,
        dItemNo_M_GRASSHOPPER_e, dItemNo_F_GRASSHOPPER_e,
        dItemNo_M_DRAGONFLY_e,   dItemNo_F_DRAGONFLY_e,
    };

    static const u16 sBugTurnInFlags[BUG_SPECIES_COUNT * 2] = {
        dSv_event_flag_c::F_0421, dSv_event_flag_c::F_0422,
        dSv_event_flag_c::F_0423, dSv_event_flag_c::F_0424,
        dSv_event_flag_c::F_0401, dSv_event_flag_c::F_0402,
        dSv_event_flag_c::F_0413, dSv_event_flag_c::F_0414,
        dSv_event_flag_c::F_0405, dSv_event_flag_c::F_0406,
        dSv_event_flag_c::F_0411, dSv_event_flag_c::F_0412,
        dSv_event_flag_c::F_0403, dSv_event_flag_c::F_0404,
        dSv_event_flag_c::F_0415, dSv_event_flag_c::F_0416,
        dSv_event_flag_c::F_0417, dSv_event_flag_c::F_0418,
        dSv_event_flag_c::F_0409, dSv_event_flag_c::F_0410,
        dSv_event_flag_c::F_0407, dSv_event_flag_c::F_0408,
        dSv_event_flag_c::F_0419, dSv_event_flag_c::F_0420,
    };

    static const char* sBugSpeciesNames[BUG_SPECIES_COUNT] = {
        "蚂蚁",      "日蝇",  "甲虫",  "螳螂",
        "锹形虫", "潮虫", "蝴蝶", "瓢虫",
        "蜗牛",    "竹节虫", "蝗虫", "蜻蜓",
    };

    static constexpr int HIDDEN_SKILL_COUNT = 7;

    static const u16 sHiddenSkillFlags[HIDDEN_SKILL_COUNT] = {
        dSv_event_flag_c::F_0339, dSv_event_flag_c::F_0338,
        dSv_event_flag_c::F_0340, dSv_event_flag_c::F_0341,
        dSv_event_flag_c::F_0342, dSv_event_flag_c::F_0343,
        dSv_event_flag_c::F_0344,
    };

    static const char* sHiddenSkillNames[HIDDEN_SKILL_COUNT] = {
        "终结斩", "盾牌攻击", "背刺斩", "碎盔斩",
        "拔刀斩", "跳跃斩", "大回旋斩",
    };

    static constexpr int LETTER_COUNT = 16;

    static const char* sLetterSenders[LETTER_COUNT] = {
        "雷纳多",        "欧库欧 1", "欧库欧 2",       "邮差",
        "卡卡利科商店", "巴恩斯 1", "巴恩斯 2",      "巴恩斯炸弹",
        "马洛商店",     "泰尔玛",    "珀尔罗",          "来自小欧库欧",
        "阿吉莎公主", "拉奈鲁观光", "沙德", "耶塔",
    };

    static constexpr int FISH_COUNT = 6;

    static const struct {
        u8 index;
        const char* name;
    } sFishSpecies[FISH_COUNT] = {
        { 3, "奥顿鲶鱼" },
        { 5, "绿鳃鱼"     },
        { 4, "臭鱼"      },
        { 0, "海拉尔鲈鱼"   },
        { 2, "海利亚梭鱼"   },
        { 1, "海利亚泥鳅"  },
    };

    static const char* sSwordNames[4] = {
        "奥顿剑", "大师剑", "木剑", "光之剑",
    };

    static const char* sShieldNames[3] = {
        "木盾", "奥顿盾", "海利亚盾",
    };

    static const char* sFusedShadowNames[3] = {
        "森林神殿",
        "鼓隆矿坑",
        "湖底神殿",
    };

    static const struct {
        u8 index;
        const char* name;
    } sMirrorShards[3] = {
        { 1, "雪顶废墟"  },
        { 2, "时之神殿"  },
        { 3, "天空之城" },
    };

    static const struct {
        u8 slot;
        u8 item;
    } sDefaultInventory[] = {
        { SLOT_0,  dItemNo_BOOMERANG_e    },
        { SLOT_1,  dItemNo_KANTERA_e      },
        { SLOT_2,  dItemNo_SPINNER_e      },
        { SLOT_3,  dItemNo_HVY_BOOTS_e    },
        { SLOT_4,  dItemNo_BOW_e          },
        { SLOT_5,  dItemNo_HAWK_EYE_e     },
        { SLOT_6,  dItemNo_IRONBALL_e     },
        { SLOT_8,  dItemNo_COPY_ROD_e     },
        { SLOT_9,  dItemNo_HOOKSHOT_e     },
        { SLOT_10, dItemNo_W_HOOKSHOT_e   },
        { SLOT_11, dItemNo_EMPTY_BOTTLE_e },
        { SLOT_12, dItemNo_EMPTY_BOTTLE_e },
        { SLOT_13, dItemNo_EMPTY_BOTTLE_e },
        { SLOT_14, dItemNo_EMPTY_BOTTLE_e },
        { SLOT_15, dItemNo_NORMAL_BOMB_e  },
        { SLOT_16, dItemNo_WATER_BOMB_e   },
        { SLOT_17, dItemNo_POKE_BOMB_e    },
        { SLOT_18, dItemNo_DUNGEON_EXIT_e },
        { SLOT_20, dItemNo_FISHING_ROD_1_e},
        { SLOT_21, dItemNo_HORSE_FLUTE_e  },
        { SLOT_22, dItemNo_ANCIENT_DOCUMENT_e },
        { SLOT_23, dItemNo_PACHINKO_e     },
    };

    ImGuiSaveEditor::ImGuiSaveEditor() {}

    void ImGuiSaveEditor::draw(bool& open) {
        ImGuiIO& io = ImGui::GetIO();
        ImGuiWindowFlags windowFlags =
            ImGuiWindowFlags_NoResize | ImGuiWindowFlags_AlwaysAutoResize;

        // ImGui::SetNextWindowBgAlpha(0.65f);

        if (ImGui::Begin("Save Editor", &open, windowFlags)) {
            if (ImGui::BeginTabBar("SaveEditorTabBar", ImGuiTabBarFlags_NoCloseWithMiddleMouseButton)) {
                if (ImGui::BeginTabItem("玩家状态")) {
                    drawPlayerStatusTab();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("位置")) {
                    drawLocationTab();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("物品栏")) {
                    drawInventoryTab();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("收集")) {
                    drawCollectionTab();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("标记")) {
                    drawFlagsTab();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("小游戏")) {
                    drawMinigameTab();
                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("配置")) {
                    drawConfigTab();
                    ImGui::EndTabItem();
                }

                ImGui::EndTabBar();
            }
        }

        ImGui::End();
    }

    void InputScalarBE(const char* label, ImGuiDataType dataType, void* pData) {
        switch (dataType) {
        case ImGuiDataType_U16: {
            u16 temp = *(BE(u16)*)pData;
            if (ImGui::InputScalar(label, dataType, &temp)) {
                *(BE(u16)*)pData = temp;
            }
            break;
        }
        case ImGuiDataType_S16: {
            s16 temp = *(BE(s16)*)pData;
            if (ImGui::InputScalar(label, dataType, &temp)) {
                *(BE(s16)*)pData = temp;
            }
            break;
        }
        case ImGuiDataType_U32: {
            u32 temp = *(BE(u32)*)pData;
            if (ImGui::InputScalar(label, dataType, &temp)) {
                *(BE(u32)*)pData = temp;
            }
            break;
        }
        case ImGuiDataType_S32: {
            s32 temp = *(BE(s32)*)pData;
            if (ImGui::InputScalar(label, dataType, &temp)) {
                *(BE(s32)*)pData = temp;
            }
            break;
        }
        case ImGuiDataType_U64: {
            u64 temp = *(BE(u64)*)pData;
            if (ImGui::InputScalar(label, dataType, &temp)) {
                *(BE(u64)*)pData = temp;
            }
            break;
        }
        case ImGuiDataType_S64: {
            s64 temp = *(BE(s64)*)pData;
            if (ImGui::InputScalar(label, dataType, &temp)) {
                *(BE(s64)*)pData = temp;
            }
            break;
        }
        case ImGuiDataType_Float: {
            f32 temp = *(BE(f32)*)pData;
            if (ImGui::InputScalar(label, dataType, &temp)) {
                *(BE(f32)*)pData = temp;
            }
            break;
        }
        }
    }

    void genSelectItemComboBox(const char* label, u8& selectItemData) {
        dSv_player_status_a_c& statusA = dComIfGs_getSaveData()->getPlayer().getPlayerStatusA();
        dSv_player_item_c& item = dComIfGs_getSaveData()->getPlayer().getItem();

        int currentSlotNo = selectItemData;
        std::string defaultLabel =
            currentSlotNo != 0xFF
            ? fmt::format("槽位 {0}（{1}）", currentSlotNo, itemMap.find(item.mItems[currentSlotNo])->second.m_name)
            : "无";

        // TODO: live update equips
        if (ImGui::BeginCombo(label, defaultLabel.c_str())) {
            if (ImGui::Selectable("无")) {
                selectItemData = 0xFF;
            }

            for (int i = 0; i < 24; i++) {
                u8 itemNo = item.mItems[i];
                if (ImGui::Selectable(fmt::format("槽位 {0}（{1}）", i, itemMap.find(itemNo)->second.m_name).c_str())) {
                    selectItemData = i;
                }
            }
            ImGui::EndCombo();
        }
    }

    void ImGuiSaveEditor::drawPlayerStatusTab() {
        const char* playerName = dComIfGs_getPlayerName();
        ImGui::Text("Player Name: ");
        ImGui::SameLine();
        char nameBuffer[8];
        snprintf(nameBuffer, sizeof(nameBuffer), "%s", playerName);
        if (ImGui::InputText("##PlayerNameInput", nameBuffer, 8)) {
            SAFE_STRCPY(dComIfGs_getPlayerName(), nameBuffer);
        }

        const char* horseName = dComIfGs_getHorseName();
        ImGui::Text("Horse Name:  ");
        ImGui::SameLine();
        char horseNameBuffer[8];
        snprintf(horseNameBuffer, sizeof(horseNameBuffer), "%s", horseName);
        if (ImGui::InputText("##HorseNameInput", horseNameBuffer, 8)) {
            SAFE_STRCPY(dComIfGs_getHorseName(), horseNameBuffer);
        }

        ImGui::Separator();

        dSv_player_status_a_c& statusA = dComIfGs_getSaveData()->getPlayer().getPlayerStatusA();
        dSv_player_status_b_c& statusB = dComIfGs_getSaveData()->getPlayer().getPlayerStatusB();

        InputScalarBE("最大体力", ImGuiDataType_U16, &statusA.mMaxLife);
        InputScalarBE("体力", ImGuiDataType_U16, &statusA.mLife);
        InputScalarBE("卢比", ImGuiDataType_U16, &statusA.mRupee);
        InputScalarBE("最大灯油", ImGuiDataType_U16, &statusA.mMaxOil);
        InputScalarBE("灯油", ImGuiDataType_U16, &statusA.mOil);

        genSelectItemComboBox("装备 X", statusA.mSelectItem[0]);
        genSelectItemComboBox("装备 Y", statusA.mSelectItem[1]);
        genSelectItemComboBox("组合装备 X", statusA.mMixItem[0]);
        genSelectItemComboBox("组合装备 Y", statusA.mMixItem[1]);


        if (ImGui::BeginCombo("服装", itemMap.find(statusA.mSelectEquip[0])->second.m_name.c_str())) {
            if (ImGui::Selectable("奥顿服装")) {
                dMeter2Info_setCloth(dItemNo_WEAR_CASUAL_e, false);
                daPy_getPlayerActorClass()->setClothesChange(0);
            }
            if (ImGui::Selectable("勇者服装")) {
                dMeter2Info_setCloth(dItemNo_WEAR_KOKIRI_e, false);
                daPy_getPlayerActorClass()->setClothesChange(0);
            }
            if (ImGui::Selectable("卓拉护甲")) {
                dMeter2Info_setCloth(dItemNo_WEAR_ZORA_e, false);
                daPy_getPlayerActorClass()->setClothesChange(0);
            }
            if (ImGui::Selectable("魔法护甲")) {
                dMeter2Info_setCloth(dItemNo_ARMOR_e, false);
                daPy_getPlayerActorClass()->setClothesChange(0);
            }
            ImGui::EndCombo();
        }

        if (ImGui::BeginCombo("剑", itemMap.find(statusA.mSelectEquip[1])->second.m_name.c_str())) {
            if (ImGui::Selectable("无")) {
                statusA.mSelectEquip[1] = dItemNo_NONE_e;
            }
            if (ImGui::Selectable("木剑")) {
                statusA.mSelectEquip[1] = dItemNo_WOOD_STICK_e;
            }
            if (ImGui::Selectable("奥顿剑")) {
                statusA.mSelectEquip[1] = dItemNo_SWORD_e;
            }
            if (ImGui::Selectable("大师剑")) {
                statusA.mSelectEquip[1] = dItemNo_MASTER_SWORD_e;
            }
            if (ImGui::Selectable("光之剑")) {
                statusA.mSelectEquip[1] = dItemNo_LIGHT_SWORD_e;
            }
            ImGui::EndCombo();
        }

        if (ImGui::BeginCombo("盾", itemMap.find(statusA.mSelectEquip[2])->second.m_name.c_str())) {
            if (ImGui::Selectable("无")) {
                statusA.mSelectEquip[2] = dItemNo_NONE_e;
            }
            if (ImGui::Selectable("木盾")) {
                statusA.mSelectEquip[2] = dItemNo_SHIELD_e;
            }
            if (ImGui::Selectable("奥顿盾")) {
                statusA.mSelectEquip[2] = dItemNo_WOOD_SHIELD_e;
            }
            if (ImGui::Selectable("海利亚盾")) {
                statusA.mSelectEquip[2] = dItemNo_HYLIA_SHIELD_e;
            }
            ImGui::EndCombo();
        }

        if (ImGui::BeginCombo("气味", itemMap.find(statusA.mSelectEquip[3])->second.m_name.c_str())) {
            if (ImGui::Selectable("无")) {
                statusA.mSelectEquip[3] = dItemNo_NONE_e;
            }
            if (ImGui::Selectable("少年的气味")) {
                statusA.mSelectEquip[3] = dItemNo_SMELL_CHILDREN_e;
            }
            if (ImGui::Selectable("伊莉亚的气味")) {
                statusA.mSelectEquip[3] = dItemNo_SMELL_YELIA_POUCH_e;
            }
            if (ImGui::Selectable("波伊的气味")) {
                statusA.mSelectEquip[3] = dItemNo_SMELL_POH_e;
            }
            if (ImGui::Selectable("臭鱼的气味")) {
                statusA.mSelectEquip[3] = dItemNo_SMELL_FISH_e;
            }
            if (ImGui::Selectable("药的气味")) {
                statusA.mSelectEquip[3] = dItemNo_SMELL_MEDICINE_e;
            }
            ImGui::EndCombo();
        }

        const char* walletSizeNames[] = {
            "普通",
            "大",
            "巨型",
        };
        int walletSize = statusA.getWalletSize();
        if (ImGui::BeginCombo("钱包容量", walletSizeNames[walletSize])) {
            if (ImGui::Selectable(walletSizeNames[WALLET])) {
                statusA.setWalletSize(WALLET);
            }
            if (ImGui::Selectable(walletSizeNames[BIG_WALLET])) {
                statusA.setWalletSize(BIG_WALLET);
            }
            if (ImGui::Selectable(walletSizeNames[GIANT_WALLET])) {
                statusA.setWalletSize(GIANT_WALLET);
            }
            ImGui::EndCombo();
        }

        if (ImGui::BeginCombo("形态", statusA.mTransformStatus == 0 ? "人类" : "狼")) {
            if (ImGui::Selectable("人类")) {
                statusA.mTransformStatus = TF_STATUS_HUMAN;
            }
            if (ImGui::Selectable("狼")) {
                statusA.mTransformStatus = TF_STATUS_WOLF;
            }
            ImGui::EndCombo();
        }

        ImGui::Separator();

        s32 hours = dKy_getdaytime_hour();
        s32 min = dKy_getdaytime_minute();
        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 2);
        if (ImGui::InputScalar("##TimeHours", ImGuiDataType_S32, &hours)) {
            hours = std::clamp(hours, 0, 23);
            statusB.setTime((hours * 15.0f) + (min / 60.0f * 15.0f));
        }

        ImGui::SameLine();
        ImGui::Text(":");
        ImGui::SameLine();

        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 2);
        if (ImGui::InputScalar("Time##TimeMinutes", ImGuiDataType_S32, &min)) {
            min = std::clamp(min, 0, 59);
            statusB.setTime((hours * 15.0f) + (min / 60.0f * 15.0f));
        }

        InputScalarBE("Date", ImGuiDataType_U16, &statusB.mDate);

        int transformLevel = 0;
        for (int i = 0; i < 4; i++) {
            if (statusB.mTransformLevelFlag & (1 << i)) {
                transformLevel++;
            }
        }
        if (ImGui::SliderInt("变身等级", &transformLevel, 0, 4)) {
            u8 newFlags = 0;
            for (int i = 0; i < transformLevel; i++) {
                newFlags |= (1 << i);
            }
            statusB.mTransformLevelFlag = newFlags;
        }

        int darkClearLevel = 0;
        for (int i = 0; i < 4; i++) {
            if (statusB.mDarkClearLevelFlag & (1 << i)) {
                darkClearLevel++;
            }
        }
        if (ImGui::SliderInt("黄昏清除等级", &darkClearLevel, 0, 3)) {
            u8 newFlags = 0;
            for (int i = 0; i < darkClearLevel; i++) {
                newFlags |= (1 << i);
            }
            statusB.mDarkClearLevelFlag = newFlags;
        }
    }

    void ImGuiSaveEditor::drawLocationTab() {
        dSv_player_return_place_c& returnPlace = dComIfGs_getSaveData()->getPlayer().getPlayerReturnPlace();
        dSv_horse_place_c& horsePlace = dComIfGs_getSaveData()->getPlayer().getHorsePlace();
        ImGui::Text("存档位置");

        ImGui::Text("Stage:    ");
        ImGui::SameLine();
        char nameBuffer[8];
        snprintf(nameBuffer, sizeof(nameBuffer), "%s", returnPlace.mName);
        if (ImGui::InputText("##SaveStageNameInput", nameBuffer, sizeof(nameBuffer))) {
            SAFE_STRCPY(returnPlace.mName, nameBuffer);
        }

        ImGui::Text("Room:     ");
        ImGui::SameLine();
        int tempRoom = returnPlace.mRoomNo;
        if (ImGui::InputInt("##SaveRoomInput", &tempRoom)) {
            returnPlace.mRoomNo = tempRoom;
        }

        ImGui::Text("Spawn ID: ");
        ImGui::SameLine();
        int tempSpawn = returnPlace.mPlayerStatus;
        if (ImGui::InputInt("##SaveSpawnInput", &tempSpawn)) {
            returnPlace.mPlayerStatus = tempSpawn;
        }

        ImGui::Separator();

        ImGui::Text("马的位置");

        ImGui::Text("Position: ");
        ImGui::SameLine();
        Vec tempPos = horsePlace.mPos;
        if (ImGui::InputFloat3("##HorsePosition", &tempPos.x)) {
            horsePlace.mPos.x = tempPos.x;
            horsePlace.mPos.y = tempPos.y;
            horsePlace.mPos.z = tempPos.z;
        }

        ImGui::Text("Angle:    ");
        ImGui::SameLine();
        int tempAngle = horsePlace.mAngleY;
        if (ImGui::InputInt("##HorsePosition", &tempAngle)) {
            horsePlace.mAngleY = tempAngle;
        }

        ImGui::Text("Stage:    ");
        ImGui::SameLine();
        char horseStageBuffer[8];
        snprintf(horseStageBuffer, sizeof(horseStageBuffer), "%s", horsePlace.mName);
        if (ImGui::InputText("##HorseStageNameInput", horseStageBuffer, sizeof(horseStageBuffer))) {
            SAFE_STRCPY(horsePlace.mName, horseStageBuffer);
        }

        ImGui::Text("Room:     ");
        ImGui::SameLine();
        int tempHorseRoom = horsePlace.mRoomNo;
        if (ImGui::InputInt("##HorseRoomInput", &tempHorseRoom)) {
            horsePlace.mRoomNo = tempHorseRoom;
        }

        ImGui::Text("Spawn ID: ");
        ImGui::SameLine();
        int tempHorseSpawn = horsePlace.mSpawnId;
        if (ImGui::InputInt("##HorseSpawnInput", &tempHorseSpawn)) {
            horsePlace.mSpawnId = tempHorseSpawn;
        }
    }

    static u8 getSlotDefault(int slot) {
        for (size_t i = 0; i < sizeof(sDefaultInventory) / sizeof(sDefaultInventory[0]); i++) {
            if (sDefaultInventory[i].slot == slot) {
                return sDefaultInventory[i].item;
            }
        }
        return dItemNo_NONE_e;
    }

    void ImGuiSaveEditor::drawInventoryTab() {
        dSv_player_item_c& item = dComIfGs_getSaveData()->getPlayer().getItem();

        if (ImGui::TreeNode("物品轮盘")) {
            if (ImGui::Button("Default All##inv_default_all")) {
                for (int slot = 0; slot < 24; slot++) {
                    dComIfGs_setItem(slot, getSlotDefault(slot));
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Clear All##inv_clear_all")) {
                for (int slot = 0; slot < 24; slot++) {
                    dComIfGs_setItem(slot, dItemNo_NONE_e);
                }
            }

            ImGuiBeginGroupPanel("道具", { 200, 100 });
            for (int slot = 0; slot < 24; slot++) {
                ImGui::Text("Slot %02d (%s): ", slot, itemMap.find(getSlotDefault(slot))->second.m_name.c_str());
                ImGui::SameLine(240.0f);
                if (ImGui::BeginCombo(fmt::format("##ItemComboBox{}", slot).c_str(), itemMap.find(item.mItems[slot])->second.m_name.c_str())) {
                    if (ImGui::Selectable("无")) {
                        dComIfGs_setItem(slot, dItemNo_NONE_e);
                    }

                    for (int i = 0; i < 254; i++) {
                        if (itemMap.find(i)->second.m_type != ITEMTYPE_EQUIP_e) continue;

                        if (ImGui::Selectable(fmt::format("{0}##item_{1}{2}", itemMap.find(i)->second.m_name, slot, i).c_str())) {
                            dComIfGs_setItem(slot, itemMap.find(i)->first);
                        }
                    }
                    ImGui::EndCombo();
                }
                ImGui::SameLine();
                if (ImGui::SmallButton(fmt::format("Default##slot_d_{}", slot).c_str())) {
                    dComIfGs_setItem(slot, getSlotDefault(slot));
                }
                ImGui::SameLine();
                if (ImGui::SmallButton(fmt::format("Clear##slot_c_{}", slot).c_str())) {
                    dComIfGs_setItem(slot, dItemNo_NONE_e);
                }
            }
            ImGuiEndGroupPanel();

            ImGui::TreePop();
        }

        if (ImGui::TreeNode("Get Item Flags")) {
            for (int i = 0; i < 254; i++) {
                if (itemMap.find(i)->second.m_name == "保留") continue;

                bool flag = dComIfGs_isItemFirstBit(i);
                if (ImGui::Checkbox(fmt::format("{0}##item_{1}", itemMap.find(i)->second.m_name, i).c_str(), &flag)) {
                    if (flag)
                        dComIfGs_onItemFirstBit(i);
                    else
                        dComIfGs_offItemFirstBit(i);
                }
            }

            ImGui::TreePop();
        }

        dSv_player_item_record_c& itemRecord = dComIfGs_getSaveData()->getPlayer().getItemRecord();
        dSv_player_item_max_c& itemMax = dComIfGs_getSaveData()->getPlayer().getItemMax();

        ImGuiBeginGroupPanel("Item Max Capacities", { 200, 100 });
        ImGui::InputScalar("箭上限", ImGuiDataType_U8, &itemMax.mItemMax[0]);
        ImGui::InputScalar("普通炸弹上限", ImGuiDataType_U8, &itemMax.mItemMax[1]);
        ImGui::InputScalar("水球炸弹上限", ImGuiDataType_U8, &itemMax.mItemMax[2]);
        ImGui::InputScalar("落花炸弹上限", ImGuiDataType_U8, &itemMax.mItemMax[3]);
        ImGuiEndGroupPanel();

        ImGuiBeginGroupPanel("Item Amounts", { 200, 100 });
        ImGui::InputScalar("箭数量", ImGuiDataType_U8, &itemRecord.mArrowNum);
        ImGui::InputScalar("弹弓数量", ImGuiDataType_U8, &itemRecord.mPachinkoNum);
        ImGui::InputScalar("Bomb Bag 1 Amount", ImGuiDataType_U8, &itemRecord.mBombNum[0]);
        ImGui::InputScalar("Bomb Bag 2 Amount", ImGuiDataType_U8, &itemRecord.mBombNum[1]);
        ImGui::InputScalar("Bomb Bag 3 Amount", ImGuiDataType_U8, &itemRecord.mBombNum[2]);
        ImGui::InputScalar("Bottle 1 Amount", ImGuiDataType_U8, &itemRecord.mBottleNum[0]);
        ImGui::InputScalar("Bottle 2 Amount", ImGuiDataType_U8, &itemRecord.mBottleNum[1]);
        ImGui::InputScalar("Bottle 3 Amount", ImGuiDataType_U8, &itemRecord.mBottleNum[2]);
        ImGui::InputScalar("Bottle 4 Amount", ImGuiDataType_U8, &itemRecord.mBottleNum[3]);
        ImGuiEndGroupPanel();
    }

    static inline void setItemFirstBit(u8 itemNo, bool owned) {
        if (owned) {
            dComIfGs_onItemFirstBit(itemNo);
        } else {
            dComIfGs_offItemFirstBit(itemNo);
        }
    }

    static inline void setEventBit(u16 flag, bool on) {
        if (on) {
            dComIfGs_onEventBit(flag);
        } else {
            dComIfGs_offEventBit(flag);
        }
    }

    static void setLetterGetFlag(int idx, bool received) {
        dSv_letter_info_c& info = dComIfGs_getSaveData()->getPlayer().getLetterInfo();
        if (received) {
            if (dComIfGs_isLetterGetFlag(idx)) return;
            dComIfGs_onLetterGetFlag(idx);
            u8 slot = dMeter2Info_getRecieveLetterNum() - 1;
            if (slot < 64) {
                dComIfGs_setGetNumber(slot, (u8)(idx + 1));
            }
        } else {
            if (!dComIfGs_isLetterGetFlag(idx)) return;
            info.mLetterGetFlags[idx >> 5] &= ~(1u << (idx & 0x1F));
            for (int j = 0; j < 64; j++) {
                if (dComIfGs_getGetNumber(j) == idx + 1) {
                    for (int k = j; k < 63; k++) {
                        dComIfGs_setGetNumber(k, dComIfGs_getGetNumber(k + 1));
                    }
                    dComIfGs_setGetNumber(63, 0);
                    break;
                }
            }
        }
    }

    void ImGuiSaveEditor::drawCollectionTab() {
        if (ImGui::TreeNode("装备")) {
            if (ImGui::TreeNode("剑")) {
                static u8 sword_list[] = {
                    dItemNo_SWORD_e,
                    dItemNo_MASTER_SWORD_e,
                    dItemNo_WOOD_STICK_e,
                    dItemNo_LIGHT_SWORD_e,
                };

                for (int i = 0; i < 4; i++) {
                    bool got = dComIfGs_isItemFirstBit(sword_list[i]) != 0;
                    if (ImGui::Checkbox(fmt::format("{0}##sword_{1}", sSwordNames[i], i).c_str(), &got)) {
                        if (got) dComIfGs_onItemFirstBit(sword_list[i]);
                        else     dComIfGs_offItemFirstBit(sword_list[i]);
                    }
                }
                ImGui::TreePop();
            }

            if (ImGui::TreeNode("盾")) {
                static u8 shield_list[] = {
                    dItemNo_SHIELD_e,
                    dItemNo_WOOD_SHIELD_e,
                    dItemNo_HYLIA_SHIELD_e,
                };

                for (int i = 0; i < 3; i++) {
                    bool got = dComIfGs_isItemFirstBit(shield_list[i]) != 0;
                    if (ImGui::Checkbox(fmt::format("{0}##shield_{1}", sShieldNames[i], i).c_str(), &got)) {
                        if (got) dComIfGs_onItemFirstBit(shield_list[i]);
                        else     dComIfGs_offItemFirstBit(shield_list[i]);
                    }
                }
                ImGui::TreePop();
            }

            // TODO: the game checks if you're in ranch clothes, and if so won't display any other tunics in the menu
            // find a way to deal with this later
            if (ImGui::TreeNode("Tunics")) {
                bool ordonClothes = dComIfGs_isItemFirstBit(dItemNo_WEAR_CASUAL_e) != 0;
                if (ImGui::Checkbox("Ordon Clothes##tunic_ordon", &ordonClothes)) {
                    setItemFirstBit(dItemNo_WEAR_CASUAL_e, ordonClothes);
                }

                bool greenTunic = dComIfGs_isCollectClothes(KOKIRI_CLOTHES_FLAG) != 0;
                if (ImGui::Checkbox("Hero's Clothes##tunic_green", &greenTunic)) {
                    if (greenTunic) dComIfGs_setCollectClothes(KOKIRI_CLOTHES_FLAG);
                    else            dComIfGs_offCollectClothes(KOKIRI_CLOTHES_FLAG);
                }

                bool zoraArmor = dComIfGs_isItemFirstBit(dItemNo_WEAR_ZORA_e) != 0;
                if (ImGui::Checkbox("Zora Armor##tunic_zora", &zoraArmor)) {
                    setItemFirstBit(dItemNo_WEAR_ZORA_e, zoraArmor);
                }

                bool magicArmor = dComIfGs_isItemFirstBit(dItemNo_ARMOR_e) != 0;
                if (ImGui::Checkbox("Magic Armor##tunic_magic", &magicArmor)) {
                    setItemFirstBit(dItemNo_ARMOR_e, magicArmor);
                }
                ImGui::TreePop();
            }
            ImGui::TreePop();
        }

        if (ImGui::TreeNode("重要道具")) {
            if (ImGui::TreeNode("融合之影")) {
                for (int i = 0; i < 3; i++) {
                    bool got = dComIfGs_isCollectCrystal((u8)i) != 0;
                    if (ImGui::Checkbox(
                            fmt::format("{0}##fs_{1}", sFusedShadowNames[i], i).c_str(), &got)) {
                        if (got) dComIfGs_onCollectCrystal((u8)i);
                        else     dComIfGs_offCollectCrystal((u8)i);
                    }
                }
                ImGui::Spacing();
                if (ImGui::Button("All##fs_all")) {
                    for (int i = 0; i < 3; i++) dComIfGs_onCollectCrystal((u8)i);
                }
                ImGui::SameLine();
                if (ImGui::Button("None##fs_clear")) {
                    for (int i = 0; i < 3; i++) dComIfGs_offCollectCrystal((u8)i);
                }
                ImGui::TreePop();
            }

            if (ImGui::TreeNode("镜之碎片")) {
                for (int i = 0; i < 3; i++) {
                    u8 idx  = sMirrorShards[i].index;
                    bool got = dComIfGs_isCollectMirror(idx) != 0;
                    if (ImGui::Checkbox(
                            fmt::format("{0}##ms_{1}", sMirrorShards[i].name, i).c_str(), &got)) {
                        if (got) dComIfGs_onCollectMirror(idx);
                        else     dComIfGs_offCollectMirror(idx);
                    }
                }
                ImGui::Spacing();
                if (ImGui::Button("All##ms_all")) {
                    for (int i = 0; i < 3; i++) dComIfGs_onCollectMirror(sMirrorShards[i].index);
                }
                ImGui::SameLine();
                if (ImGui::Button("None##ms_clear")) {
                    for (int i = 0; i < 3; i++) dComIfGs_offCollectMirror(sMirrorShards[i].index);
                }
                ImGui::TreePop();
            }
            ImGui::TreePop();
        }

        if (ImGui::TreeNode("Heart Pieces & Poe Souls")) {
            if (ImGui::TreeNode("波伊之魂")) {
                int poeCount = dComIfGs_getPohSpiritNum();
                ImGui::Text("Collected:");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(100.0f);
                if (ImGui::InputInt("##poe_count", &poeCount)) {
                    if (poeCount < 0) poeCount = 0;
                    if (poeCount > 60) poeCount = 60;
                    dComIfGs_setPohSpiritNum((u8)poeCount);
                }
                ImGui::SameLine();
                ImGui::TextDisabled("/ 60");
                ImGui::Spacing();
                if (ImGui::Button("All 60##poe_all")) {
                    dComIfGs_setPohSpiritNum(60);
                }
                ImGui::SameLine();
                if (ImGui::Button("Clear##poe_clear")) {
                    dComIfGs_setPohSpiritNum(0);
                }
                ImGui::TreePop();
            }

            if (ImGui::TreeNode("Heart Pieces")) {
                int maxLife = dComIfGs_getMaxLife();
                int hearts  = maxLife / 5;
                int pieces  = maxLife % 5;
                ImGui::Text("Max Life:");
                ImGui::SameLine();
                ImGui::SetNextItemWidth(160.0f);
                if (ImGui::InputInt("##max_life", &maxLife, 1, 5)) {
                    if (maxLife < 15)  maxLife = 15;
                    if (maxLife > 100) maxLife = 100;
                    dComIfGs_setMaxLife((u8)maxLife);
                    u16 maxHealth = (dComIfGs_getMaxLife() / 5) * 4;
                    if (dComIfGs_getLife() > maxHealth) {
                        dComIfGs_setLife(maxHealth);
                    }
                }
                ImGui::SameLine();
                ImGui::TextDisabled("(%d hearts + %d pieces)", hearts, pieces);
                ImGui::Spacing();
                if (ImGui::Button("3 Hearts##hp_min")) {
                    dComIfGs_setMaxLife(15);
                    dComIfGs_setLife(12);
                }
                ImGui::SameLine();
                if (ImGui::Button("20 Hearts##hp_max")) {
                    dComIfGs_setMaxLife(100);
                    dComIfGs_setLife(80);
                }
                ImGui::TreePop();
            }
            ImGui::TreePop();
        }

        if (ImGui::TreeNode("金甲虫")) {
            if (ImGui::BeginTable("GoldenBugTable", 5,
                                  ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
                ImGui::TableSetupColumn("Species");
                ImGui::TableSetupColumn("Male");
                ImGui::TableSetupColumn("Female");
                ImGui::TableSetupColumn("M \xe2\x86\x92 Agitha");  // M → Agitha
                ImGui::TableSetupColumn("F \xe2\x86\x92 Agitha");  // F → Agitha
                ImGui::TableHeadersRow();

                for (int species = 0; species < BUG_SPECIES_COUNT; species++) {
                    int maleIdx   = species * 2;
                    int femaleIdx = species * 2 + 1;
                    u8 maleItem   = sBugItemIds[maleIdx];
                    u8 femaleItem = sBugItemIds[femaleIdx];
                    u16 maleFlag   = sBugTurnInFlags[maleIdx];
                    u16 femaleFlag = sBugTurnInFlags[femaleIdx];

                    ImGui::TableNextRow();

                    ImGui::TableSetColumnIndex(0);
                    ImGui::TextUnformatted(sBugSpeciesNames[species]);

                    ImGui::TableSetColumnIndex(1);
                    bool maleOwned = dComIfGs_isItemFirstBit(maleItem) != 0;
                    if (ImGui::Checkbox(fmt::format("##bugM_own_{}", species).c_str(), &maleOwned)) {
                        setItemFirstBit(maleItem, maleOwned);
                    }

                    ImGui::TableSetColumnIndex(2);
                    bool femaleOwned = dComIfGs_isItemFirstBit(femaleItem) != 0;
                    if (ImGui::Checkbox(fmt::format("##bugF_own_{}", species).c_str(), &femaleOwned)) {
                        setItemFirstBit(femaleItem, femaleOwned);
                    }

                    ImGui::TableSetColumnIndex(3);
                    bool maleGiven = dComIfGs_isEventBit(maleFlag) != 0;
                    if (ImGui::Checkbox(fmt::format("##bugM_giv_{}", species).c_str(), &maleGiven)) {
                        setEventBit(maleFlag, maleGiven);
                    }

                    ImGui::TableSetColumnIndex(4);
                    bool femaleGiven = dComIfGs_isEventBit(femaleFlag) != 0;
                    if (ImGui::Checkbox(fmt::format("##bugF_giv_{}", species).c_str(), &femaleGiven)) {
                        setEventBit(femaleFlag, femaleGiven);
                    }
                }

                ImGui::EndTable();
            }

            ImGui::Spacing();
            if (ImGui::Button("Collect All##bugs_all")) {
                for (int i = 0; i < BUG_SPECIES_COUNT * 2; i++) {
                    dComIfGs_onItemFirstBit(sBugItemIds[i]);
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Clear All##bugs_clear")) {
                for (int i = 0; i < BUG_SPECIES_COUNT * 2; i++) {
                    dComIfGs_offItemFirstBit(sBugItemIds[i]);
                    dComIfGs_offEventBit(sBugTurnInFlags[i]);
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Give All to Agitha##bugs_giveall")) {
                for (int i = 0; i < BUG_SPECIES_COUNT * 2; i++) {
                    dComIfGs_onEventBit(sBugTurnInFlags[i]);
                }
            }
            ImGui::TreePop();
        }

        if (ImGui::TreeNode("隐藏技能")) {
            for (int i = 0; i < HIDDEN_SKILL_COUNT; i++) {
                bool learned = dComIfGs_isEventBit(sHiddenSkillFlags[i]) != 0;
                if (ImGui::Checkbox(
                        fmt::format("{0}##skill_{1}", sHiddenSkillNames[i], i).c_str(), &learned)) {
                    setEventBit(sHiddenSkillFlags[i], learned);
                }
            }
            ImGui::Spacing();
            if (ImGui::Button("Learn All##skills_all")) {
                for (int i = 0; i < HIDDEN_SKILL_COUNT; i++) {
                    dComIfGs_onEventBit(sHiddenSkillFlags[i]);
                }
            }
            ImGui::SameLine();
            if (ImGui::Button("Forget All##skills_clear")) {
                for (int i = 0; i < HIDDEN_SKILL_COUNT; i++) {
                    dComIfGs_offEventBit(sHiddenSkillFlags[i]);
                }
            }
            ImGui::TreePop();
        }

        if (ImGui::TreeNode("Collection Logs")) {
            if (ImGui::TreeNode("邮差信件")) {
                for (int i = 0; i < LETTER_COUNT; i++) {
                    bool had = dComIfGs_isLetterGetFlag(i) != 0;
                    if (ImGui::Checkbox(
                            fmt::format("{0}##letter_{1}", sLetterSenders[i], i).c_str(), &had)) {
                        setLetterGetFlag(i, had);
                    }
                }
                ImGui::Spacing();
                if (ImGui::Button("Receive All##letters_all")) {
                    for (int i = 0; i < LETTER_COUNT; i++) setLetterGetFlag(i, true);
                }
                ImGui::SameLine();
                if (ImGui::Button("Clear All##letters_clear")) {
                    for (int i = 0; i < LETTER_COUNT; i++) setLetterGetFlag(i, false);
                }
                ImGui::TreePop();
            }

            if (ImGui::TreeNode("钓鱼记录")) {
                dSv_fishing_info_c& fish = dComIfGs_getSaveData()->getPlayer().getFishingInfo();
                if (ImGui::BeginTable("FishTable", 3,
                                      ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
                    ImGui::TableSetupColumn("Species");
                    ImGui::TableSetupColumn("已捕获");
                    ImGui::TableSetupColumn("Biggest (cm)");
                    ImGui::TableHeadersRow();

                    for (int i = 0; i < FISH_COUNT; i++) {
                        u8 idx = sFishSpecies[i].index;
                        ImGui::TableNextRow();

                        ImGui::TableSetColumnIndex(0);
                        ImGui::TextUnformatted(sFishSpecies[i].name);

                        ImGui::TableSetColumnIndex(1);
                        int count = dComIfGs_getFishNum(idx);
                        ImGui::SetNextItemWidth(100.0f);
                        if (ImGui::InputInt(fmt::format("##fish_c_{}", i).c_str(), &count, 1, 10)) {
                            if (count < 0) count = 0;
                            if (count > 999) count = 999;
                            fish.mFishCount[idx] = (u16)count;
                        }

                        ImGui::TableSetColumnIndex(2);
                        int size = dComIfGs_getFishSize(idx);
                        ImGui::SetNextItemWidth(100.0f);
                        if (ImGui::InputInt(fmt::format("##fish_s_{}", i).c_str(), &size, 1, 10)) {
                            if (size < 0) size = 0;
                            if (size > 255) size = 255;
                            dComIfGs_setFishSize(idx, (u8)size);
                        }
                    }
                    ImGui::EndTable();
                }
                ImGui::TreePop();
            }
            ImGui::TreePop();
        }
    }

    void drawFlagList(const char* id, BE(u32)& flags) {
        u32 tempFlagField = flags;

        for (int i = 31; i >= 0; i--) {
            if ((31 - i) % 8) {
                ImGui::SameLine();
            }

            bool flag = tempFlagField & (1 << i);
            if (ImGui::Checkbox(fmt::format("{0}{1}", id, i).c_str(), &flag)) {
                if (flag)
                    tempFlagField |= (1 << i);
                else
                    tempFlagField &= ~(1 << i);

                flags = tempFlagField;
            }
        }
    }

    static inline void genDungeonItemCheckbox(dSv_memBit_c& membit, const char* label, int flag) {
        bool tempFlag = membit.isDungeonItem(flag);
        if (ImGui::Checkbox(label, &tempFlag)) {
            if (tempFlag)
                membit.onDungeonItem(flag);
            else
                membit.offDungeonItem(flag);
        }
    }
    
    static void genCommonAreaFlags(dSv_memBit_c& membit) {
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10.0f);

        genDungeonItemCheckbox(membit, "Got Map", dSv_memBit_c::MAP);
        ImGui::SameLine(230.0f);
        genDungeonItemCheckbox(membit, "Got Compass", dSv_memBit_c::COMPASS);

        genDungeonItemCheckbox(membit, "Got Boss Key", dSv_memBit_c::BOSS_KEY);
        ImGui::SameLine(230.0f);
        genDungeonItemCheckbox(membit, "Saw Boss Demo", dSv_memBit_c::STAGE_BOSS_DEMO);

        genDungeonItemCheckbox(membit, "Got Heart Container", dSv_memBit_c::STAGE_LIFE);
        ImGui::SameLine(230.0f);
        genDungeonItemCheckbox(membit, "Defeated Boss", dSv_memBit_c::STAGE_BOSS_ENEMY);

        genDungeonItemCheckbox(membit, "Defeated Miniboss", dSv_memBit_c::STAGE_BOSS_ENEMY_2);
        ImGui::SameLine(230.0f);
        genDungeonItemCheckbox(membit, "Got Ooccoo", dSv_memBit_c::OOCCOO_NOTE);

        int keyTemp = membit.getKeyNum();
        if (ImGui::SliderInt("Keys", &keyTemp, 0, 5)) {
            membit.setKeyNum(keyTemp);
        }
    }

    static void genMembitFlags(const char* id, dSv_memBit_c& membit) {
        ImGuiBeginGroupPanel("Chest", { 100, 100 });
        for (int j = 0; j < 2; j++) {
            drawFlagList(fmt::format("##_tbox{}", j).c_str(), membit.mTbox[j]);
        }
        ImGuiEndGroupPanel();

        ImVec2 post_tbox_cursor = ImGui::GetCursorPos();

        ImGui::SameLine();

        ImGuiBeginGroupPanel("切换", { 100, 100 });
        for (int j = 0; j < 4; j++) {
            drawFlagList(fmt::format("##_switch{}", j).c_str(), membit.mSwitch[j]);
        }
        ImGuiEndGroupPanel();

        ImVec2 post_switch_cursor = ImGui::GetCursorPos();

        ImGui::SetCursorPos(post_tbox_cursor);

        ImGuiBeginGroupPanel("Item", { 100, 100 });
        for (int j = 0; j < 1; j++) {
            drawFlagList(fmt::format("##_item{}", j).c_str(), membit.mItem[j]);
        }
        ImGuiEndGroupPanel();
        ImVec2 post_item_custor = ImGui::GetCursorPos();

        ImGui::SetCursorPos({post_item_custor.x, post_switch_cursor.y});
        // genCommonAreaFlags(membit);
    }

    template <typename FlagIter, typename FlagTester>
    requires requires(FlagIter a, FlagTester tester) {
        --a; ++a; a < a; *a;
        a + 1;
        { tester(*a) } -> std::convertible_to<bool>;
    }
    static void sortByFlags(FlagIter begin, FlagIter end, FlagTester&& flagTester) {
        if (begin == end) return;

        auto fullEnd = end;

        // We want to find the location of where we can swap our `On` flags to.
        // We're gonna put the `Off` bits first, and the `On` bits last. 0 < 1
        // We can achieve this by skipping all the `On` bits at the end.

        // backtrack until we find a bit that is off
        while (begin < --end && flagTester(*end)) {
            // move the end pointer back while we find on bits
        }

        // end should now be pointing to a bit that is off
        while (begin < end) {
            // if there's a flag that's on
            if (flagTester(*begin)) {
                // move it to the end
                std::rotate(begin, begin + 1, fullEnd);
                // move back the end of where we're checking
                --end;
                // begin will now point to the next piece of data
                // because we've rotated the data >= begin to the left
            } else {
                // not on, check next flag
                ++begin;
            }
        }
    }

    
    static void genAreaFlagTable(uint8_t areaIndex, dSv_memBit_c& membit) {
        const auto LoadFlag = [&](const EventAreaFlags& flag) -> bool {
            switch (flag.flag.type) {
            case AreaFlagType::Item: {
                return membit.isItem(flag.flag.flagID);
            } break;
            case AreaFlagType::Switch: {
                return membit.isSwitch(flag.flag.flagID);
            } break;
            case AreaFlagType::Tbox: {
                return membit.isTbox(flag.flag.flagID);
            } break;
            }
            return false;
        };

        const auto SetFlag = [&](const AreaFlagInd& flag, bool set) -> void {
            if (set) {
                switch (flag.type) {
                case AreaFlagType::Item: {
                    membit.onItem(flag.flagID);
                } break;
                case AreaFlagType::Switch: {
                    membit.onSwitch(flag.flagID);
                } break;
                case AreaFlagType::Tbox: {
                    membit.onTbox(flag.flagID);
                } break;
                }
            } else {
                switch (flag.type) {
                case AreaFlagType::Item: {
                    membit.offItem(flag.flagID);
                } break;
                case AreaFlagType::Switch: {
                    membit.offSwitch(flag.flagID);
                } break;
                case AreaFlagType::Tbox: {
                    membit.offTbox(flag.flagID);
                } break;
                }
            }
        };

        const auto LoadMultiByteFlag = [&](const AreaFlagMultibit& flag) -> uint8_t {
            BE(u32)* areaFlags = nullptr;
            switch (flag.type) {
            case AreaFlagType::Item: {
                areaFlags = membit.mItem;
            } break;
            case AreaFlagType::Switch: {
                areaFlags = membit.mSwitch;
            } break;
            case AreaFlagType::Tbox: {
                areaFlags = membit.mTbox;
            } break;
            }
            assert(areaFlags != nullptr);
            return (areaFlags[flag.index] & flag.mask) >> flag.shift;
        };

        const auto SetMultiByteFlag = [&](const AreaFlagMultibit& flag, uint8_t val) -> void {
            BE(u32)* areaFlags = nullptr;
            switch (flag.type) {
            case AreaFlagType::Item: {
                areaFlags = membit.mItem;
            } break;
            case AreaFlagType::Switch: {
                areaFlags = membit.mSwitch;
            } break;
            case AreaFlagType::Tbox: {
                areaFlags = membit.mTbox;
            } break;
            }

            areaFlags[flag.index] &= ~flag.mask;
            areaFlags[flag.index] |= (val << flag.shift) & flag.mask;
        };

        auto iter = imguiAreaFlagLookup.find(areaIndex);
        if (iter == imguiAreaFlagLookup.end()) return;

        auto& areaFlags = iter->second;

        static ImGuiTextFilter filter;
        filter.Draw();  // Search bar

        ImVec2 flagTableSize = {700, 400};
        if (ImGui::BeginTable("Area Flags", 3,
                              ImGuiTableFlags_ScrollY | ImGuiTableFlags_ScrollX |
                                  ImGuiTableFlags_Sortable,
                              flagTableSize))
        {
            ImGui::TableSetupScrollFreeze(0, 1);
            constexpr int COLUMN_FLAG = 0, COLUMN_BIT = 1, COLUMN_DESC = 2;
            ImGui::TableSetupColumn("Flag");
            ImGui::TableSetupColumn("Byte:Bit");
            ImGui::TableSetupColumn("Description");
            ImGui::TableHeadersRow();

            // if we're sorting by whether the flag is set or not,
            // we want to re-sort whenever a flag updates, which means every frame cuz we don't
            // know when it changes. otherwise only re-sort when the sort is dirty
            if (auto* sort = ImGui::TableGetSortSpecs();
                sort != nullptr && sort->SpecsCount > 0 &&
                (sort->SpecsDirty || sort->Specs[0].ColumnIndex == COLUMN_FLAG))
            {
                const auto column = sort->Specs[0].ColumnIndex;
                const auto direction = sort->Specs[0].SortDirection;

                // if we're sorting by flags, do special sort, regular sort is bad for sorting
                // bools it can swap values that are the same, and that causes constant
                // reordering
                if (column == COLUMN_FLAG) {
                    if (direction == ImGuiSortDirection_Ascending) {
                        sortByFlags(std::begin(areaFlags.bitFlags), std::end(areaFlags.bitFlags),
                                    LoadFlag);
                    } else {
                        sortByFlags(std::rbegin(areaFlags.bitFlags), std::rend(areaFlags.bitFlags),
                                    LoadFlag);
                    }
                } else {
                    const auto cmp = [column](const EventAreaFlags& l,
                                              const EventAreaFlags& r) -> bool {
                        switch (column) {
                        case COLUMN_DESC:
                            return l.description < r.description;
                        case COLUMN_BIT:
                            return l.GetFlagID() < r.GetFlagID();
                        }
                        return false;
                    };

                    if (direction == ImGuiSortDirection_Ascending) {
                        std::sort(std::begin(areaFlags.bitFlags), std::end(areaFlags.bitFlags),
                                  cmp);
                    } else {
                        std::sort(std::rbegin(areaFlags.bitFlags), std::rend(areaFlags.bitFlags),
                                  cmp);
                    }
                }

                sort->SpecsDirty = false;
            }

            for (const auto& e : areaFlags.bitFlags) {
                std::string formattedBitLocation =
                    fmt::format("{0:02X}:{1:02X}", e.byteIndex, e.bitIndex);

                if (!filter.PassFilter(e.description.c_str()) &&
                    !filter.PassFilter(formattedBitLocation.c_str()))
                {
                    continue;
                }

                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                bool flag = LoadFlag(e);
                if (ImGui::Checkbox(fmt::format("##_unused_area_flag_{}", e.flag.flagID).c_str(), &flag)) {
                    SetFlag(e.flag, flag);
                }

                ImGui::TableNextColumn();
                ImGui::TextUnformatted(formattedBitLocation.c_str());
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(e.description.c_str());
            }
            ImGui::EndTable();
        }

        for (const auto& multiByteFlag : areaFlags.multibyteFlags) {
            auto flagValue = LoadMultiByteFlag(multiByteFlag.flag);

            const char* currentVal = "UNKNOWN";

            auto enumValIter = multiByteFlag.enumValues.find(flagValue);
            if (enumValIter != multiByteFlag.enumValues.end()) {
                currentVal = enumValIter->second;
            }

            if (ImGui::BeginCombo(multiByteFlag.name, currentVal)) {
                for (const auto& [val, name] : multiByteFlag.enumValues) {
                    if (ImGui::Selectable(name)) {
                        SetMultiByteFlag(multiByteFlag.flag, val);
                    }
                }
                ImGui::EndCombo();
            }
        }

        genCommonAreaFlags(membit);
    }

    static void drawCurrentRegionFlags()
    {
        dSv_memBit_c& membit = g_dComIfG_gameInfo.info.mMemory.mBit;
        auto* stageData = dComIfGp_getStageStagInfo();
        if (!stageData)
            return;
        uint8_t stageIndex = dStage_stagInfo_GetSaveTbl(stageData);

        genAreaFlagTable(stageIndex, membit);

        if (ImGui::TreeNode("Flag Matrix")) {
            genMembitFlags("##TempSceneFlags", membit);
            ImGui::TreePop();
        }

        stage_stag_info_class* pstag = dComIfGp_getStageStagInfo();
        if (pstag != nullptr) {
            int stageNo = dStage_stagInfo_GetSaveTbl(pstag);
            if (ImGui::Button("Save##SaveTempFlags")) {
                dComIfGs_putSave(stageNo);
            }

            ImGui::SameLine();

            if (ImGui::Button("Load##LoadSaveFlags")) {
                dComIfGs_getSave(stageNo);
            }
        }
    }

    void ImGuiSaveEditor::drawFlagsTab() {
        if (ImGui::TreeNode("Current Region Flags")) {
            drawCurrentRegionFlags();
            ImGui::TreePop();
        }

        if (ImGui::TreeNode("Region Saved Flags")) {
            static const std::map<uint8_t, const char*> regionNames = {
                { 0x00, "Ordon"               },
                { 0x01, "Hyrule Sewers"       },
                { 0x02, "Faron"               },
                { 0x03, "Eldin"               },
                { 0x04, "Lanayru"             },
                { 0x06, "Hyrule Field"        },
                { 0x07, "Sacred Grove"        },
                { 0x08, "Snowpeak"            },
                { 0x09, "Castle Town"         },
                { 0x0A, "Gerudo Desert"       },
                { 0x0B, "Fishing Pond"        },
                { 0x10, "森林神殿"       },
                { 0x11, "鼓隆矿坑"         },
                { 0x12, "湖底神殿"      },
                { 0x13, "Arbiter's Grounds"   },
                { 0x14, "雪顶废墟"      },
                { 0x15, "时之神殿"      },
                { 0x16, "天空之城"     },
                { 0x17, "Palace of Twilight"  },
                { 0x18, "Hyrule Castle"       },
                { 0x19, "Caves"               },
                { 0x1A, "Lake Hylia Long Cave"},
                { 0x1B, "Grottos"             }
            };

            if (m_selectedRegion.name == nullptr)
            {
                const auto& firstRegion = *regionNames.find(0);
                m_selectedRegion = { firstRegion.first, firstRegion.second };
            }

            if (ImGui::BeginCombo("区域", m_selectedRegion.name)) {
                for (const auto& [id, name] : regionNames) {
                    if (ImGui::Selectable(name)) {
                        m_selectedRegion = {id, name};
                    }
                }
                ImGui::EndCombo();
            }

            dSv_memBit_c& membit = dComIfGs_getSaveData()->mSave[m_selectedRegion.id].mBit;

            genAreaFlagTable(m_selectedRegion.id, membit);
            
            if (ImGui::TreeNode("Flag Matrix")) {
                genMembitFlags("##SaveSceneFlags", membit);

                ImGui::TreePop();
            }

            ImGui::TreePop();
        }

        if (ImGui::TreeNode("Event Flags")) {
            dSv_event_c& event = dComIfGs_getSaveData()->mEvent;

            static ImGuiTextFilter filter;
            filter.Draw(); // Search bar

            ImVec2 flagTableSize = {700, 400};
            if (ImGui::BeginTable("Events", 4,
                                  ImGuiTableFlags_ScrollY | ImGuiTableFlags_ScrollX | ImGuiTableFlags_Sortable,
                                  flagTableSize))
            {
                ImGui::TableSetupScrollFreeze(0, 1);
                constexpr int COLUMN_FLAG = 0, COLUMN_NAME = 1, COLUMN_LOC = 2, COLUMN_DESC = 3;
                ImGui::TableSetupColumn("Flag");
                ImGui::TableSetupColumn("名称");
                ImGui::TableSetupColumn("位置");
                ImGui::TableSetupColumn("Description");
                ImGui::TableHeadersRow();

                // if we're sorting by whether the flag is set or not, 
                // we want to re-sort whenever a flag updates, which means every frame cuz we don't know when it changes.
                // otherwise only re-sort when the sort is dirty
                if (auto* sort = ImGui::TableGetSortSpecs();
                    sort != nullptr && sort->SpecsCount > 0 &&
                    (sort->SpecsDirty || sort->Specs[0].ColumnIndex == COLUMN_FLAG))
                {
                    const auto column = sort->Specs[0].ColumnIndex;
                    const auto direction = sort->Specs[0].SortDirection;

                    // if we're sorting by flags, do special sort, regular sort is bad for sorting bools
                    // it can swap values that are the same, and that causes constant reordering
                    if (column == COLUMN_FLAG) {
                        const auto testEventFunc = [&event](const duskImguiEventFlagEntry& flag) -> bool {
                            return event.isEventBit(flag.flagID);
                        };

                        if (direction == ImGuiSortDirection_Ascending) {
                            sortByFlags(std::begin(duskImguiEventFlags),
                                        std::end(duskImguiEventFlags), testEventFunc);
                        } else {
                            sortByFlags(std::rbegin(duskImguiEventFlags),
                                        std::rend(duskImguiEventFlags), testEventFunc);
                        }
                    } else {
                        const auto cmp = [column](const duskImguiEventFlagEntry& l,
                                                  const duskImguiEventFlagEntry& r) -> bool {
                            switch (column) {
                            case COLUMN_NAME: return l.flagName < r.flagName;
                            case COLUMN_LOC:  return l.location < r.location;
                            case COLUMN_DESC: return l.description < r.description;
                            default:          return false;
                            }
                        };

                        if (direction == ImGuiSortDirection_Ascending) {
                            std::sort(std::begin(duskImguiEventFlags),
                                      std::end(duskImguiEventFlags), cmp);
                        } else {
                            std::sort(std::rbegin(duskImguiEventFlags),
                                      std::rend(duskImguiEventFlags), cmp);
                        }
                    }

                    sort->SpecsDirty = false;
                }
                
                for (const auto& e : duskImguiEventFlags) {
                    if (!filter.PassFilter(e.location.c_str()) &&
                        !filter.PassFilter(e.description.c_str()) &&
                        !filter.PassFilter(e.flagName.c_str()))
                    {
                        continue;
                    }

                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    bool flag = event.getEventReg(e.flagID);
                    if (ImGui::Checkbox(("##" + e.flagName).c_str(), &flag)) {
                        if (flag) {
                            event.onEventBit(e.flagID);
                        } else {
                            event.offEventBit(e.flagID);
                        }
                    }

                    ImGui::TableNextColumn();
                    ImGuiStringViewText(e.flagName);
                    ImGui::TableNextColumn();
                    ImGuiStringViewText(e.location);
                    ImGui::TableNextColumn();
                    ImGuiStringViewText(e.description);
                }
                ImGui::EndTable();
            }

            // event values that are stored as u8s in the event flags
            for (const auto& e : duskImguiU8Events) {
                int v = event.mEvent[e.byteInd];
                if (ImGui::InputInt(e.description, &v)) {
                    v = std::clamp(v, 0, 0xff);
                    event.mEvent[e.byteInd] = (u8)v;
                }
            }            

            // event values that are stored as u16s in the event flags
            for (const auto& e : duskImguiU16Events) {
                int v = (event.mEvent[e.byteInd] << 8) | event.mEvent[e.byteInd + 1];
                if (ImGui::InputInt(e.description, &v)) {
                    v = std::clamp(v, 0, 0xffff);
                    event.mEvent[e.byteInd] = (u8)(v >> 8);
                    event.mEvent[e.byteInd + 1] = (u8)v;
                }
            }            

            // event values that are stored as swapped u16s in the event flags
            for (const auto& e : duskImguiSwappedU16Events) {
                int v = (event.mEvent[e.byteInd + 1] << 8) | event.mEvent[e.byteInd];
                if (ImGui::InputInt(e.description, &v)) {
                    v = std::clamp(v, 0, 0xffff);
                    event.mEvent[e.byteInd + 1] = (u8)(v >> 8);
                    event.mEvent[e.byteInd] = (u8)v;
                }
            }

            if (ImGui::TreeNode("Event Matrix")) {
                for (int e = 0; e < 255; e++) {
                    ImGui::Text("%03d ", e);
                    ImGui::SameLine(80.0f);
                    for (int i = 7; i >= 0; i--) {
                        bool flag = event.mEvent[e] & (1 << i);
                        if (ImGui::Checkbox(fmt::format("##event{0}{1}", e, i).c_str(), &flag)) {
                            if (flag)
                                event.mEvent[e] |= (1 << i);
                            else
                                event.mEvent[e] &= ~(1 << i);
                        }
                        ImGui::SameLine();
                    }
                    ImGui::NewLine();
                }
                ImGui::TreePop();
            }
            ImGui::TreePop();
        }
    }

    void ImGuiSaveEditor::drawMinigameTab() {
        dSv_MiniGame_c& minigame = dComIfGs_getSaveData()->getMiniGame();
        InputScalarBE("STAR Game Time (Milliseconds)", ImGuiDataType_U32, &minigame.mHookGameTime);
        InputScalarBE("Snowboard Race Time (Milliseconds)", ImGuiDataType_U32, &minigame.mRaceGameTime);
        InputScalarBE("弹果飞行得分", ImGuiDataType_U32, &minigame.mBalloonScore);
    }

    void ImGuiSaveEditor::drawConfigTab() {
        dSv_player_config_c& config = dComIfGs_getSaveData()->getPlayer().getConfig();
        ImGui::Checkbox("启用震动", (bool*)&config.mVibration);

        static const char* kTargetTypeNames[] = {"按住", "切换"};
        if (ImGui::BeginCombo("锁定类型", kTargetTypeNames[config.mAttentionType])) {
            if (ImGui::Selectable("按住")) {
                config.mAttentionType = 0;
            }
            if (ImGui::Selectable("切换")) {
                config.mAttentionType = 1;
            }
            ImGui::EndCombo();
        }

        static const char* kSoundModeNames[] = { "单声道", "立体声", "环绕声" };
        const char* current = (config.mSoundMode < 3) ? kSoundModeNames[config.mSoundMode]
                                                      : "未知";
        if (ImGui::BeginCombo("声音", current)) {
            for (u8 i = 0; i < 3; i++) {
                bool selected = (config.mSoundMode == i);
                if (ImGui::Selectable(kSoundModeNames[i], selected)) {
                    config.mSoundMode = i;
                }
                if (selected) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
    }
}
