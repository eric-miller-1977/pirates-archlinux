#include "formatter_package_3a_test_support.h"
#include "formatter_package_3c_test_support.h"
#include "utf8_name_lifecycle_support.h"

#include <algorithm>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "core/TextWrap.h"
#include "core/TextFormat.h"
#include "core/Utf8FormatName.h"
#include "core/Utf8Text.h"
#include "game/Challenge.h"
#include "game/CityQueries.h"
#include "game/GameGlobals.h"
#include "game/GameState.h"
#include "scene/PirateCaptainEncounter.h"
#include "town/TownGossip.h"
#include "town/TownLeaders.h"
#include "town/TownUtf8Chain.h"

int GovernorTestFormatLetterOfMarque(int initialCost, short favor, int nation, bool* utf8Published,
                                         bool forceUtf8Failure);

namespace {
void Require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

void SetName(NameRecord& record, const std::string& text, int gender, int plural = 0) {
    LifecycleTest::SetRecord(record, text, gender, plural);
}

void ResetWorld() {
    Package3AReset();
    Package3AResetGameState();
    Package3C::Reset();

    g_elapsedGameTicks = 0;
    std::memset(g_missions, 0, sizeof(g_missions));
    std::memset(g_deliveryMissions, 0, sizeof(g_deliveryMissions));
    std::memset(g_villainQuests, 0, sizeof(g_villainQuests));
    std::memset(g_eventLog, 0, sizeof(g_eventLog));
    std::memset(g_mapQuests, 0, sizeof(g_mapQuests));
    std::memset(g_warPeace, 0, sizeof(g_warPeace));
    g_logEventCount = 0;
    g_player.nRelativesFound = 4;
    for (int city = 0; city < CITY_COUNT; ++city) {
        SetName(g_cityNames[city], "CITY_" + std::to_string(city),
                city % 2 == 0 ? NG_MALE : NG_FEMALE);
    }
    for (int pirate = 0; pirate < TOP_PIRATE_COUNT; ++pirate) {
        SetName(g_topPirateNames[pirate], "PIRATE_" + std::to_string(pirate), NG_MALE);
    }
    for (int villain = 0; villain < 3; ++villain) {
        SetName(g_evilNames[villain], "EVIL_" + std::to_string(villain), NG_MALE);
    }
    for (int criminal = 0; criminal < 5; ++criminal) {
        SetName(g_criminalNames[criminal], "CRIMINAL_" + std::to_string(criminal), NG_MALE);
    }
}

void Initialize() {
    ResetWorld();
    Package3AInitializeFormatter();
    Package3ASetPlayerNames();
}

std::string WrappedLiteral(const char* literal, int width) {
    const std::string saved(g_strBuffer);
    std::strncpy(g_strBuffer, literal, sizeof(g_strBuffer) - 1);
    g_strBuffer[sizeof(g_strBuffer) - 1] = '\0';
    WordWrap(width, 0);
    const std::string wrapped(g_strBuffer);
    std::strncpy(g_strBuffer, saved.c_str(), sizeof(g_strBuffer) - 1);
    g_strBuffer[sizeof(g_strBuffer) - 1] = '\0';
    return wrapped;
}

std::string WrapExpectedUtf8(const std::string& text, int width) {
    Require(text.size() < sizeof(g_strBuffer), "expected fixture does not fit the production text buffer");
    const std::string saved(g_strBuffer);
    std::memcpy(g_strBuffer, text.data(), text.size());
    g_strBuffer[text.size()] = '\0';
    WordWrap(width, 0);
    const std::string wrapped(g_strBuffer);
    std::memcpy(g_strBuffer, saved.data(), saved.size());
    g_strBuffer[saved.size()] = '\0';
    return wrapped;
}

std::string FormatExpected(const char* source, const std::vector<Utf8FormatArgument>& arguments) {
    Utf8Text formatted;
    Require(g_textFormatter.FormatUtf8(source, arguments, &formatted),
            std::string("expected production-format fixture failed: ") + source);
    return std::string(formatted.Bytes());
}

std::string FormatExpectedLiteral(const char* source) {
    Utf8Text formatted;
    Require(g_textFormatter.FormatUtf8Literal(source, &formatted),
            std::string("expected production literal fixture failed: ") + source);
    return std::string(formatted.Bytes());
}

std::string EscapeDiagnosticText(const std::string& text) {
    static const char hex[] = "0123456789ABCDEF";
    std::string result;
    for (unsigned char byte : text) {
        if (byte == '\\n') result += "\\\\n";
        else if (byte == '\\r') result += "\\\\r";
        else if (byte == '\\t') result += "\\\\t";
        else if (byte < 0x20 || byte == 0x7F) {
            result += "\\\\x";
            result += hex[byte >> 4];
            result += hex[byte & 0x0F];
        } else {
            result.push_back(static_cast<char>(byte));
        }
    }
    return result;
}

void RequireValidUtf8Buffer() {
    Utf8Text value;
    Require(Utf8Text::TryCreate(g_strBuffer, value), "production consumer emitted malformed UTF-8");
}

void TestTypedCatalogueKeys() {
    SetName(g_evilNames[0], "EVIL_DISTINCT", NG_MALE);
    SetName(g_cityNames[1], "DESTINATION_MALE", NG_MALE);
    SetName(g_cityNames[2], "ORIGIN_MALE", NG_MALE);
    SetName(g_cityNames[3], "OBSERVED_FEMALE", NG_FEMALE);
    SetName(g_cityNames[4], "DESTINATION_BRANCH_B", NG_MALE);

    const auto evil = Utf8FormatName::TryCreate(g_evilNames[0]);
    const auto destination = Utf8FormatName::TryCreate(g_cityNames[1]);
    const auto origin = Utf8FormatName::TryCreate(g_cityNames[2]);
    const auto observed = Utf8FormatName::TryCreate(g_cityNames[3]);
    const auto branchBDestination = Utf8FormatName::TryCreate(g_cityNames[4]);
    Require(evil && destination && origin && observed && branchBDestination,
            "typed-name fixtures must be valid");

    // 306D04D1: the source arguments are name, city 1, city 2, days. The
    // Russian row moves the numeric placeholder before city argument 2.
    std::vector<Utf8FormatArgument> branchA{
        *evil, *destination, *origin, Utf8FormatArgument::Number(37)};
    Utf8Text outputA;
    const char* sourceA =
        "The evil @EVILNAME is on his way to @CITYNAME, he set sail from @CITYNAME @NUM days ago.\n";
    Require(g_textFormatter.FormatUtf8(sourceA, branchA, &outputA),
            "306D04D1 must resolve through the production Russian catalogue");
    const std::string textA(outputA.Bytes());
    const std::size_t nameAt = textA.find("EVIL_DISTINCT");
    const std::size_t destinationAt = textA.find("DESTINATION_MALE");
    const std::size_t numberAt = textA.find("37");
    const std::size_t originAt = textA.find("ORIGIN_MALE");
    Require(nameAt < destinationAt && destinationAt < numberAt && numberAt < originAt,
            "306D04D1 must place the numeric argument between its two distinct city arguments");

    // D17701D0: order-preserving branch-B control. CITYNAME argument 1 is
    // the female observed/starting city; CITYNAME argument 2 is the male target.
    std::vector<Utf8FormatArgument> branchB{
        *evil, *observed, Utf8FormatArgument::Number(23), *branchBDestination};
    Utf8Text outputB;
    const char* sourceB =
        "The evil @EVILNAME was seen in @CITYNAME, but set sail @NUM days ago in the direction of @CITYNAME.\n";
    Require(g_textFormatter.FormatUtf8(sourceB, branchB, &outputB),
            "D17701D0 must resolve through the production Russian catalogue");
    const std::string textB(outputB.Bytes());
    const std::size_t observedAt = textB.find("OBSERVED_FEMALE");
    const std::size_t branchBNumberAt = textB.find("23");
    const std::size_t branchBDestinationAt = textB.find("DESTINATION_BRANCH_B");
    Require(observedAt < branchBNumberAt && branchBNumberAt < branchBDestinationAt,
            "D17701D0 must preserve female-city, number, male-destination order");

    // Runtime resolver failures are atomic and separate from the Python
    // static-catalogue contract.
    Utf8Text unchanged;
    Require(Utf8Text::TryCreate("KEEP_OUTPUT", unchanged), "cannot make the output sentinel");
    const std::string sentinel(unchanged.Bytes());
    std::strcpy(g_strBuffer, "KEEP_BUFFER");

    std::vector<Utf8FormatArgument> invalidIndex{
        Utf8FormatArgument::ListIndex(999)};
    Require(!g_textFormatter.FormatUtf8("@ITEM", invalidIndex, &unchanged),
            "out-of-range @ITEM index must fail at runtime");
    Require(unchanged.Bytes() == sentinel, "invalid-index failure changed the caller's Utf8Text output");
    Require(std::string(g_strBuffer) == "KEEP_BUFFER", "invalid-index failure changed g_strBuffer");

    std::vector<Utf8FormatArgument> wrongKind{
        Utf8FormatArgument::ListIndex(0)};
    Require(!g_textFormatter.FormatUtf8("@NUM", wrongKind, &unchanged),
            "wrong numeric argument kind must fail at runtime");
    Require(unchanged.Bytes() == sentinel, "wrong-kind failure changed the caller's Utf8Text output");
    Require(std::string(g_strBuffer) == "KEEP_BUFFER", "wrong-kind failure changed g_strBuffer");
}

void TestTownUtf8ChainWholeFallback() {
    std::strcpy(g_strBuffer, "ORIGINAL_BUFFER");
    TownUtf8Chain wrongKind;
    wrongKind.SetTokens("@NUM",
                        {TownUtf8Chain::Argument::ListIndex(0)},
                        [] { g_textFormatter.SetText("legacy-first-fragment"); });
    wrongKind.AppendLiteral(" + legacy-second-fragment",
                            [] { g_textFormatter.AppendText(" + legacy-second-fragment"); });
    Require(!wrongKind.Publish(), "wrong-kind chain must use the legacy fallback");
    Require(Package3CUtf8FallbackLogCount() == 1,
            "a failed Russian UTF-8 chain must emit one diagnostic before legacy replay");
    Require(std::string(Package3CLastUtf8FallbackLog()).find("@NUM") != std::string::npos,
            "the fallback diagnostic must identify the source fragment that failed");
    Require(std::string(g_strBuffer) == "legacy-first-fragment + legacy-second-fragment",
            "fallback did not replay the complete SetText/AppendText chain from its first SetText");

    // Force staging overflow on the append. The legacy formatter is allowed
    // to truncate to its existing 4096-byte output contract, but the fallback
    // must still replay both source operations in their original order.
    const std::string first(4000, 'A');
    const std::string second(300, 'B');
    TownUtf8Chain overflow;
    overflow.SetLiteral(first.c_str(), [&] { g_textFormatter.SetText(first.c_str()); });
    overflow.AppendLiteral(second.c_str(), [&] { g_textFormatter.AppendText(second.c_str()); });
    Require(!overflow.Publish(), "overflowing logical chain must use the legacy fallback");
    Require(std::strlen(g_strBuffer) == sizeof(g_strBuffer) - 1,
            "legacy fallback must retain its bounded output capacity");
    Require(std::string(g_strBuffer, 4000) == first,
            "overflow fallback lost or reordered the original SetText fragment");
    Require(std::string(g_strBuffer + 4000) == std::string(95, 'B'),
            "overflow fallback did not replay the AppendText fragment after SetText");

    // WordWrap is a chain operation too. A failed typed fragment must replay
    // SetText, AppendText, and then the original wrap in the exact order.
    const std::string expectedWrapped = WrappedLiteral(
        "legacy first fragment plus appended second fragment", 18);
    TownUtf8Chain wrappedFallback;
    wrappedFallback.SetTokens("@NUM",
                              {TownUtf8Chain::Argument::ListIndex(0)},
                              [] { g_textFormatter.SetText("legacy first fragment"); });
    wrappedFallback.AppendLiteral(" plus appended second fragment",
                                  [] { g_textFormatter.AppendText(" plus appended second fragment"); });
    wrappedFallback.Wrap(18, 0);
    Require(!wrappedFallback.Publish(), "wrong-kind wrapped chain must use legacy fallback");
    Require(std::string(g_strBuffer) == expectedWrapped,
            "legacy fallback must run WordWrap only after replaying every original text fragment");
}

void TestNearbyVillainBranchA() {
    ResetWorld();
    SetName(g_evilNames[0], "EVIL_A_DISTINCT", NG_MALE);
    SetName(g_cityNames[7], "DEST_CITY_A", NG_MALE);
    SetName(g_cityNames[4], "START_CITY_A", NG_MALE);

    Package3C::SetClosestCityMissionResult(1);
    g_missions[1].ship = 12;
    g_missions[1].villainQuestIndex = 1;
    g_villainQuests[1].villain = V_Mendoza;
    g_ships[12].type = ST_Sloop;
    g_ships[12].startingCity = 4;
    g_ships[12].destinationCity = 7;
    g_ships[12].createdTime = 0;
    g_elapsedGameTicks = TICKS_PER_MONTH;

    g_strBuffer[0] = '\0';
    Require(CommentAboutNearbyVillainQuests(7) == 1, "TownGossip branch A should append a villain rumour");
    RequireValidUtf8Buffer();

    const std::string result(g_strBuffer);
    const std::size_t nameAt = result.find("EVIL_A_DISTINCT");
    const std::size_t destinationAt = result.find("DEST_CITY_A");
    const std::size_t numberAt = result.find("32");
    const std::size_t originAt = result.find("START_CITY_A");
    Require(nameAt < destinationAt && destinationAt < numberAt && numberAt < originAt,
            "TownGossip branch A must preserve its source argument meanings and catalogue reorder");
    Require(result.find("Hmmmm") != std::string::npos ||
            result.find("запишу") != std::string::npos,
            "TownGossip branch A must append the independent Hmmmm continuation");
    Require(Package3C::AddedLogEvents() == 1, "branch A must append one event-log entry");
    Require(Package3C::LastLogEventArg1() == 4, "branch A must log the villain's starting city");
    Require(Package3C::LastLogEventArg2() == V_Mendoza, "branch A must log the villain kind");
    Require(Package3C::UpdatedVillainQuests() == 1, "branch A must update its active villain quest");
}

void TestNearbyVillainBranchB() {
    ResetWorld();
    SetName(g_evilNames[0], "EVIL_B_DISTINCT", NG_MALE);
    SetName(g_cityNames[7], "OBSERVED_CITY_FEMALE", NG_FEMALE);
    SetName(g_cityNames[3], "TARGET_CITY_MALE", NG_MALE);

    Package3C::SetClosestCityMissionResult(1);
    g_missions[1].ship = 13;
    g_missions[1].villainQuestIndex = 1;
    g_villainQuests[1].villain = V_Mendoza;
    g_ships[13].type = ST_Sloop;
    g_ships[13].startingCity = 7;
    g_ships[13].destinationCity = 3;
    g_ships[13].createdTime = 0;
    g_elapsedGameTicks = TICKS_PER_MONTH * 21 / 30;
    std::strcpy(g_strBuffer, "EXISTING_CALLER_PREFIX|");

    Require(CommentAboutNearbyVillainQuests(7) == 1, "TownGossip branch B should append a villain rumour");
    RequireValidUtf8Buffer();

    const std::string result(g_strBuffer);
    const std::size_t prefixAt = result.find("EXISTING_CALLER_PREFIX|");
    const std::size_t nameAt = result.find("EVIL_B_DISTINCT");
    const std::size_t observedAt = result.find("OBSERVED_CITY_FEMALE");
    const std::size_t numberAt = result.find("23");
    const std::size_t targetAt = result.find("TARGET_CITY_MALE");
    Require(prefixAt == 0 && nameAt < observedAt && observedAt < numberAt && numberAt < targetAt,
            "D17701D0 branch B must append to the caller prefix in female-city/number/male-city order");
    Require(Package3C::AddedLogEvents() == 1, "branch B must append one event-log entry");
    Require(Package3C::LastLogEventArg1() == 3, "branch B must log the villain's destination city");
    Require(Package3C::LastLogEventArg2() == V_Mendoza, "branch B must log the villain kind");
    Require(Package3C::UpdatedVillainQuests() == 1, "branch B must update its active villain quest");
}

void TestNearbyVillainNoMatchLeavesBuffer() {
    ResetWorld();
    Package3C::SetClosestCityMissionResult(0);
    std::strcpy(g_strBuffer, "UNCHANGED");
    Require(CommentAboutNearbyVillainQuests(5) == 0, "missing mission must return zero");
    Require(std::string(g_strBuffer) == "UNCHANGED",
            "return-zero TownGossip path must not alter the caller's output buffer");
    Require(Package3C::AddedLogEvents() == 0 && Package3C::UpdatedVillainQuests() == 0,
            "return-zero TownGossip path must not record or update a quest");
}

void ResetGossipCase() {
    Package3AResetGameState();
    Package3C::Reset();
    g_strBuffer[0] = '\0';
    for (int city = 0; city < MAJOR_CITY_COUNT; ++city) {
        g_cityStats[city].nation = NAT_English;
        SetName(g_cityNames[city], "GOSSIP_CITY_" + std::to_string(city), city % 2 == 0 ? NG_MALE : NG_FEMALE);
    }
}

void TestGoodsPricesAndIndices() {
    const char* expectedItems[] = {
        "", "", "Предметы роскоши", "Товары", "Пряности", "Сахар"
    };
    for (int good = GT_Luxuries; good <= GT_Sugar; ++good) {
        for (int price : {1, 17}) {
            ResetGossipCase();
            g_player.stock[good] = 50;
            g_cityStats[0].nation = NAT_English;
            g_cities[0].goodPrices[good] = price;
            Package3C::SetRandomSequence({0});

            Require(CommentAboutDaughterOrUpgradeOrGoods(0) == 1,
                    "goods gossip must find the current city as the best market");
            RequireValidUtf8Buffer();
            const std::string result(g_strBuffer);
            Require(result.find("GOSSIP_CITY_0") != std::string::npos,
                    "goods gossip must include the selected city's distinct name");
            Require(result.find(expectedItems[good]) != std::string::npos,
                    "goods gossip must resolve the exact ITEM index");
            Require(result.find("Купец платит " + std::to_string(price)) != std::string::npos,
                    "goods gossip must distinguish literal price 1 from a Number placeholder");
            Require(result.find('\x01') != std::string::npos,
                    "local goods translation must preserve the currency control byte 0x01");
            Require(Package3C::RandomCalls() == 1,
                    "local goods branch must consume exactly its original branch-selection random value");
            Require(result.find("@ITEM") == std::string::npos && result.find("@NUM") == std::string::npos,
                    "goods gossip left an unresolved token in the output");
        }

        // Exercise the non-local city branch as well; only city 1 is eligible,
        // so the source must select the matching small/large-city wording.
        for (int price : {1, 17}) {
            ResetGossipCase();
            for (int city = 0; city < MAJOR_CITY_COUNT; ++city) {
                g_cityStats[city].flags = CF_Invisible;
            }
            g_cityStats[1].flags = CF_None;
            g_cityStats[1].nation = NAT_English;
            SetName(g_cityNames[1], "REMOTE_GOODS_CITY", NG_FEMALE);
            g_player.stock[good] = 50;
            g_cities[1].goodPrices[good] = price;
            Package3C::SetRandomSequence({0});

            Require(CommentAboutDaughterOrUpgradeOrGoods(0) == 1,
                    "remote goods gossip must choose the only eligible non-current city");
            RequireValidUtf8Buffer();
            const std::string result(g_strBuffer);
            Require(result.find("REMOTE_GOODS_CITY") != std::string::npos,
                    "remote goods gossip must resolve the selected city's distinct name");
            Require(result.find(expectedItems[good]) != std::string::npos,
                    "remote goods gossip must resolve the exact ITEM index");
            Require(result.find("дают " + std::to_string(price)) != std::string::npos,
                    "remote goods gossip must distinguish literal price 1 from a Number placeholder");
            Require(result.find('\x01') != std::string::npos,
                    "remote goods translation must preserve the currency control byte 0x01");
            Require(Package3C::RandomCalls() == 1,
                    "remote goods branch must consume exactly its original branch-selection random value");
        }
    }
}

void TestUpgradeSetAppendComposition() {
    const char* upgradeNames[] = {
        "Медная обшивка", "Хлопковые паруса", "Тройные гамаки", "Железный набор корпуса",
        "Цепные ядра", "Картечь", "Мелкозернистый порох", "Бронзовые пушки"
    };
    const char* upgradeEffects[] = {
        "быстрее поворачивать", "ходить под парусами быстрее", "брать на борт больше команды",
        "лучше выдерживать повреждения", "повреждать паруса противника", "наносить урон команде противника",
        "стрелять на большее расстояние", "стрелять точнее"
    };

    for (int upgradeIndex = 0; upgradeIndex < 8; ++upgradeIndex) {
        ResetGossipCase();
        const int targetCity = upgradeIndex == 0 ? 8 : upgradeIndex;
        for (int city = 0; city < MAJOR_CITY_COUNT; ++city) {
            g_cityStats[city].flags = CF_Invisible;
        }
        g_cityStats[0].flags = CF_None;
        g_cityStats[targetCity].flags = CF_None;
        g_cities[targetCity].daughterBeauty = 0;
        g_ships[0].upgrades = 0;
        SetName(g_cityNames[targetCity], "UPGRADE_DESTINATION_" + std::to_string(upgradeIndex), NG_FEMALE);
        Package3C::SetRandomSequence({1});

        Require(CommentAboutDaughterOrUpgradeOrGoods(0) == 1,
                "upgrade branch must find the only eligible shipwright");
        RequireValidUtf8Buffer();
        const std::string result(g_strBuffer);
        Require(result.find("UPGRADE_DESTINATION_" + std::to_string(upgradeIndex)) != std::string::npos,
                "upgrade SetText must include the selected city");
        Require(result.find(upgradeNames[upgradeIndex]) != std::string::npos,
                "upgrade SetText must resolve the expected UPGRADE list index");
        Require(result.find(upgradeEffects[upgradeIndex]) != std::string::npos,
                "upgrade AppendText must resolve the matching UPGRADED list index");
        Require(g_curUpgradeOffered == upgradeIndex,
                "candidate scan must retain its original upgrade-index global mutation");
        Require(Package3C::RandomCalls() == 1,
                "upgrade branch must consume exactly one branch-selection random value");
    }

    // A return-zero path intentionally leaves the text untouched while the
    // candidate scan still mutates g_curUpgradeOffered.
    ResetGossipCase();
    for (int city = 0; city < MAJOR_CITY_COUNT; ++city) {
        if (city != 5) g_cityStats[city].flags = CF_Invisible;
    }
    g_cityStats[0].flags = CF_None;
    g_cityStats[5].flags = CF_None;
    g_cities[5].daughterBeauty = 2;
    g_ships[0].upgrades = 1 << 7;
    std::strcpy(g_strBuffer, "BUFFER_MUST_STAY");
    Package3C::SetRandomSequence({1});
    Require(CommentAboutDaughterOrUpgradeOrGoods(0) == 0,
            "owned upgrade should leave the upgrade-gossip branch without a result");
    Require(std::string(g_strBuffer) == "BUFFER_MUST_STAY",
            "upgrade return-zero path must not touch the output buffer");
    Require(g_curUpgradeOffered == 7,
            "upgrade return-zero path must retain the candidate-loop global mutation");
    Require(Package3C::RandomCalls() == 1,
            "upgrade return-zero path must retain the original branch-selection RNG call");
}

void TestDaughterBranches() {
    // Dynamic, not-yet-introduced daughter in another city.
    ResetGossipCase();
    for (int city = 0; city < MAJOR_CITY_COUNT; ++city) {
        if (city != 1) g_cityStats[city].flags = CF_Invisible;
    }
    g_cityStats[0].flags = CF_None;
    g_cityStats[1].flags = CF_None;
    g_cities[1].daughterBeauty = DB_Beautiful;
    g_cities[1].romanceProgress = RP_None;
    SetName(g_cityNames[1], "DAUGHTER_CITY_DYNAMIC", NG_FEMALE);
    Package3C::SetRandomSequence({2});
    Require(CommentAboutDaughterOrUpgradeOrGoods(0) == 1, "dynamic daughter branch should succeed");
    RequireValidUtf8Buffer();
    Require(std::string(g_strBuffer).find("DAUGHTER_CITY_DYNAMIC") != std::string::npos,
            "not-introduced daughter branch must use its dynamic CITYNAME argument");
    Require(Package3C::RandomCalls() == 1, "dynamic daughter branch must consume exactly one branch-selection RNG call");

    // This source branch is unreachable in ordinary current state; exercise it
    // with the synthetic negative romance-progress fixture recorded by audit.
    ResetGossipCase();
    for (int city = 0; city < MAJOR_CITY_COUNT; ++city) {
        if (city != 1) g_cityStats[city].flags = CF_Invisible;
    }
    g_cityStats[0].flags = CF_None;
    g_cityStats[1].flags = CF_None;
    g_cities[1].daughterBeauty = DB_Beautiful;
    g_cities[1].romanceProgress = -1;
    SetName(g_cityNames[1], "INTRODUCED_DAUGHTER_CITY", NG_MALE);
    Package3C::SetRandomSequence({2});
    Require(CommentAboutDaughterOrUpgradeOrGoods(0) == 1, "synthetic introduced daughter branch should succeed");
    RequireValidUtf8Buffer();
    Require(std::string(g_strBuffer).find("INTRODUCED_DAUGHTER_CITY") != std::string::npos,
            "synthetic introduced daughter branch must use its dynamic CITYNAME argument");
    Require(Package3C::RandomCalls() == 1, "synthetic introduced daughter branch must consume one branch-selection RNG call");

    // Current-city variants are literal-only SetText operations and overwrite
    // an existing bartender prefix rather than appending to it.
    ResetGossipCase();
    g_cities[0].daughterBeauty = DB_Beautiful;
    g_cities[0].romanceProgress = RP_None;
    std::strcpy(g_strBuffer, "PREFIX_THAT_MUST_BE_OVERWRITTEN");
    Package3C::SetRandomSequence({2});
    Require(CommentAboutDaughterOrUpgradeOrGoods(0) == 1, "literal current-city daughter branch should succeed");
    const std::string currentCity(g_strBuffer);
    Require(currentCity.find("PREFIX_THAT_MUST_BE_OVERWRITTEN") == std::string::npos,
            "daughter SetText must overwrite rather than append to the caller prefix");
    Require(currentCity.find("Вы уже представлены дочери губернатора?") != std::string::npos,
            "literal daughter SetText must resolve its existing Russian catalogue row");
    Require(Package3C::RandomCalls() == 1, "literal daughter branch must consume one branch-selection RNG call");

    ResetGossipCase();
    g_cities[0].daughterBeauty = DB_Beautiful;
    g_cities[0].romanceProgress = -1;
    Package3C::SetRandomSequence({2});
    Require(CommentAboutDaughterOrUpgradeOrGoods(0) == 1, "literal introduced current-city daughter branch should succeed");
    Require(std::string(g_strBuffer).find("представили губернаторской дочке.") != std::string::npos,
            "introduced current-city daughter branch must resolve its existing Russian literal row");
    Require(Package3C::RandomCalls() == 1, "introduced literal daughter branch must consume one branch-selection RNG call");
}

void TestPirateCaptainCooldown() {
    ResetWorld();
    g_cityStats[2].flags = (eCityFlags)(g_cityStats[2].flags | CF_Cooldown);
    const std::string expected = WrapExpectedUtf8(
        FormatExpectedLiteral(
            "'Since you were last here the men have set out to sea seeking plunder. They should return in a few months.'\n"),
        48);

    SpeakToPirateCaptain(2);
    Require(Package3C::Messages().size() == 1, "pirate captain cooldown should display one MessageBox");
    Require(Package3C::Messages()[0].text == expected,
            "pirate captain cooldown MessageBox text differs from exact production WordWrap output");
    Require(Package3C::Messages()[0].pirateModelPresent,
            "pirate captain cooldown must reach MessageBox with the non-null test SceneModel");
    Require(Package3C::PirateSceneBegins() == 1 && Package3C::PirateSceneEnds() == 1,
            "pirate captain cooldown must balance Begin/End scene helpers");
    Require(Package3C::PirateModelPresentAtMessage() == 1,
            "pirate captain test model must be observed at MessageBox entry");
    Require((g_cityStats[2].flags & CF_Cooldown) != 0,
            "pirate captain cooldown path must retain the pre-existing cooldown flag");
    Require(g_pirateCaptainNextAnimation == PIRATE_CAPTAIN_ANIM_SPEAK &&
            g_pirateCaptainAnimationMs == 1.0,
            "GetAnimation() null stub must produce deterministic zero-duration timing");
}

void TestMayorGovernorDelivery() {
    ResetWorld();
    const int city = 0;
    const int destination = 5;
    // Isolate the fixture: zero-initialized cities otherwise also look like
    // English, visible, low-wealth governor candidates.
    for (int candidate = 0; candidate < MAJOR_CITY_COUNT; ++candidate) {
        g_cityStats[candidate].nation = NAT_Spanish;
        g_cityStats[candidate].flags = CF_Invisible;
    }
    g_cityStats[city].nation = NAT_English;
    // The mayor's current city is visible to the player but is not itself a
    // valid destination for the new governor mission.
    g_cityStats[city].flags = CF_NoHarbour;
    g_cityStats[city].wealthLevel = 200;
    g_cityStats[destination].nation = NAT_English;
    g_cityStats[destination].flags = CF_None;
    g_cityStats[destination].wealthLevel = 0;
    // WordWrap intentionally changes underscores to spaces; keep the marker alphanumeric.
    SetName(g_cityNames[destination], "MAYORDESTINATION", NG_FEMALE);
    g_warPeace[NAT_Spanish * NATION_SLOTS + NAT_English] = WP_War;
    Package3C::SetRandomSequence({NAT_Spanish});

    const auto destinationName = Utf8FormatName::TryCreate(g_cityNames[destination]);
    const auto playerName = Utf8FormatName::TryCreate(g_playerName);
    Require(destinationName.has_value() && playerName.has_value(),
            "mayor exact-text expected names must be valid");
    const std::string first = FormatExpected(
        "'I have been appointed as the new governor of @CITYNAME. ",
        {*destinationName});
    const std::string last = FormatExpected(
        "@PCNAME, I assume you will protect my ship from harm as I travel to assume my new duties.'\n",
        {*playerName});
    const std::string middle = FormatExpectedLiteral("I have big plans for economic growth. ");
    const std::string expected = WrapExpectedUtf8(first + middle + last, 48);

    SpeakToMayor(city);
    Require(Package3C::Messages().size() == 1, "mayor governor delivery should show one introductory MessageBox");
    const std::string& actual = Package3C::Messages()[0].text;
    if (actual != expected) {
        throw std::runtime_error(
            "mayor MessageBox differs from exact production UTF-8 output after WordWrap(48, 0); expected(" +
            std::to_string(expected.size()) + ")='" + EscapeDiagnosticText(expected) +
            "' actual(" + std::to_string(actual.size()) + ")='" + EscapeDiagnosticText(actual) + "'");
    }
    Require(Package3C::Messages()[0].text.find("MAYORDESTINATION") != std::string::npos,
            "mayor message must resolve the new governor destination city");
    Require(Package3C::Messages()[0].text.find("Иван") != std::string::npos,
            "mayor message must resolve the player's NameRecord");
    Require(Package3C::SpawnedDeliveryMissions() == 1 &&
            Package3C::LastSpawnedMissionType() == MT_DeliverNewGovernor,
            "mayor path must create the original delivery mission after the MessageBox");
    const int deliveryMission = g_cities[city].escortOrAttackMission;
    Require(deliveryMission > 0,
            "mayor path must retain the delivery mission index in the source city");
    Require(g_missions[deliveryMission].city == destination,
            "mayor path must send the new governor to the selected destination city");
    Require((g_ships[g_missions[deliveryMission].ship].flags & SF_FollowingPlayer) != 0,
            "mayor delivery ship must keep the original following-player flag");
    Require(Package3C::LeaderSceneBegins() == 1 && Package3C::LeaderSceneEnds() == 1,
            "mayor path must balance Begin/End leader scene helpers");
    Require(Package3C::RandomCalls() == 1, "mayor path must retain its single enemy-nation RNG call");
}

void TestAbbotAmnesty() {
    ResetWorld();
    g_player.nRelativesFound = 4;
    g_cityStats[0].nation = NAT_English;
    g_cityStats[1].nation = NAT_Spanish;
    g_player.favorWithNations[NAT_Spanish] = -2;
    g_cities[0].escortOrAttackMission = 0;
    Package3C::SetClosestCityMissionResult(1); // The Raymondo branch is already active.
    Package3C::SetClosestCityMask(-1, 1); // SpeakToAbbot calls GetClosestCity with nationMask -1.
    Package3C::SetChoices({0, MBR_CANCELLED});
    SetName(g_cityNames[1], "ABBOT_DESTINATION", NG_MALE);

    const int nation = g_cityStats[1].nation;
    const auto destinationName = Utf8FormatName::TryCreate(g_cityNames[1]);
    const auto playerName = Utf8FormatName::TryCreate(g_playerName);
    Require(destinationName.has_value() && playerName.has_value(),
            "abbot exact-text expected names must be valid");
    const std::string offerFirst = FormatExpected(
        "'I see that the @NATIONALITY have put a price on your head, yet I sense that you are a basically good person. ",
        {Utf8FormatArgument::ListIndex(static_cast<std::size_t>(nation))});
    const std::string offerSecond = FormatExpected(
        "If you wish I will send Brother Paolo to my friend, the Governor of @CITYNAME, and he will grant you amnesty upon my recommendation.'\n",
        {*destinationName});
    const std::string offerChoices = FormatExpected(
        " I will escort Brother Paolo personally.\n No, I despise the @NATIONALITY.\n",
        {Utf8FormatArgument::ListIndex(static_cast<std::size_t>(nation))});
    const std::string expectedOffer = WrapExpectedUtf8(offerFirst + offerSecond, 44) + offerChoices;
    const std::string expectedFollowup =
        FormatExpected("Godspeed, good captain @PCNAME.\n", {*playerName});

    SpeakToAbbot(0);
    Require(Package3C::Messages().size() == 2,
            "abbot amnesty path should show the offer and the follow-up MessageBox");
    Require(Package3C::Messages()[0].text == expectedOffer,
            "abbot amnesty offer must match exact production UTF-8 Set/Append/WordWrap composition");
    Require(Package3C::Messages()[1].text == expectedFollowup,
            "abbot escort follow-up must match exact production PCNAME token output");
    RequireValidUtf8Buffer();
    // The exact expected offer above is formatted with cityNames[1]; comparing
    // the whole MessageBox verifies the resolved NameRecord without assuming
    // its encoded bytes equal the fixture label "ABBOT_DESTINATION".
    Require(Package3C::SpawnedDeliveryMissions() == 1 &&
            Package3C::LastSpawnedMissionType() == MT_DeliverAmnestyProposal,
            "accepting Brother Paolo escort must create the amnesty delivery mission");
    Require(g_cities[0].escortOrAttackMission > 0,
            "abbot must store the created mission in the source city");
    Require((g_cityStats[0].flags & CF_Cooldown) != 0,
            "abbot visit must set cooldown before displaying the offer");
    Require(Package3C::LeaderSceneBegins() == 1 && Package3C::LeaderSceneEnds() == 1,
            "abbot amnesty path must balance Begin/End leader scene helpers");
}

void TestAbbotRefusalCooldown() {
    ResetWorld();
    g_bJesuitRelations = true;
    g_player.specialItems[IT_JesuitArtifact] = 0;
    const char* refusal = g_textAbbotNoHelp;
    const std::string expected = WrappedLiteral(refusal, 48);

    SpeakToAbbot(0);
    Require(Package3C::Messages().size() == 1, "Jesuit refusal must show one MessageBox");
    Require(Package3C::Messages()[0].text == expected,
            "Jesuit refusal MessageBox text must match exact production WordWrap output");
    Require((g_cityStats[0].flags & CF_Cooldown) != 0,
            "Jesuit refusal must consume the city's cooldown exactly as the accepted offer path");
    Require(Package3C::SpawnedDeliveryMissions() == 0,
            "Jesuit refusal must not create a delivery mission");
    Require(Package3C::LeaderSceneBegins() == 1 && Package3C::LeaderSceneEnds() == 1,
            "Jesuit refusal must balance Begin/End leader scene helpers");
}

void TestIndianChiefRefusalCooldown(int artifact, int indianFavor, const char* refusal, const char* caseName) {
    ResetWorld();
    g_bIndianRelations = true;
    g_cities[0].escortOrAttackMission = 0;
    g_cityStats[0].flags = CF_None;
    g_player.specialItems[IT_IndianArtifact] = static_cast<unsigned char>(artifact);
    g_player.favorWithNations[NAT_Indian] = indianFavor;
    const std::string expected = WrappedLiteral(refusal, 32);

    SpeakToIndianChief(0);
    Require(Package3C::Messages().size() == 1,
            std::string(caseName) + " must show exactly one MessageBox");
    Require(Package3C::Messages()[0].text == expected,
            std::string(caseName) + " MessageBox text must match exact production WordWrap(32, 0) output");
    Require((g_cityStats[0].flags & CF_Cooldown) != 0,
            std::string(caseName) + " must consume the village cooldown");
    Require(g_cities[0].escortOrAttackMission == 0 && Package3C::SpawnedDeliveryMissions() == 0,
            std::string(caseName) + " must not create or assign a raid mission");
    Require(Package3C::RandomCalls() == 0,
            std::string(caseName) + " refusal must not consume RNG");
    Require(Package3C::LeaderSceneBegins() == 1 && Package3C::LeaderSceneEnds() == 1,
            std::string(caseName) + " must balance Begin/End leader scene helpers");
}

void TestActivePirateCaptainControl() {
    ResetWorld();
    g_bPirateHavenRelations = true;
    g_player.favorWithNations[NAT_Pirate] = HAVEN_HOSTILE_FAVOR_BELOW - 1; // The active-captain branch must bypass haven refusal.
    g_topPirates[0].ordinal = 1;
    g_topPirates[1].goldPlundered = 100;
    g_topPirates[1].baseCity = 1;
    g_topPirates[1].ordinal = 3;
    g_topPirates[1].flags = TPF_PlayerGotTreasure;
    const std::string grudge = FormatExpected("You'll soon regret stealing my buried treasure.", {});
    const std::string continuation =
        FormatExpected(" Now go away you little pile of dog poop or I'll give you the Black Spot.\n", {});
    const std::string expected = WrapExpectedUtf8(grudge + continuation, 48);

    SpeakToPirateCaptain(1);
    Require(Package3C::Messages().size() == 1,
            "L6 active pirate-captain control must show exactly one MessageBox");
    Require(Package3C::Messages()[0].text == expected,
            "L6 must retain the active-captain treasure-grudge literal and its wrapped continuation");
    Require(Package3C::Messages()[0].text.find("You're a filthy pirate-hunter") == std::string::npos &&
            Package3C::Messages()[0].text.find("How goes the plunder") == std::string::npos,
            "L6 active captain must not enter either no-captain haven-refusal branch");
    Require(Package3C::Messages()[0].pirateModelPresent &&
            Package3C::PirateModelPresentAtMessage() == 1,
            "L6 must retain the non-null test captain model at MessageBox entry");
    Require(Package3C::LastPirateSceneCaptain() == 0,
            "L6 must pass active top-pirate index minus one to the scene stub");
    Require(Package3C::PirateSceneBegins() == 1 && Package3C::PirateSceneEnds() == 1,
            "L6 must balance Begin/End pirate-captain scene helpers");
    Require((g_cityStats[1].flags & CF_Cooldown) == 0,
            "L6 active-captain control must not invent a cooldown mutation");
    Require(Package3C::SpawnedDeliveryMissions() == 0 && Package3C::RandomCalls() == 0,
            "L6 treasure-grudge control must not start a raid or consume RNG");
}

void TestPirateRefusal(const char* scenario) {
    ResetWorld();
    g_bPirateHavenRelations = true;
    if (std::string(scenario) == "pirate_hunter_refusal") {
        g_player.favorWithNations[NAT_Pirate] = -2;
        const std::string expected = WrappedLiteral(g_textPirateHunter, 48);
        SpeakToPirateCaptain(1);
        Require(Package3C::Messages().size() == 1, "pirate-hunter refusal must show one MessageBox");
        Require(Package3C::Messages()[0].text == expected,
                "pirate-hunter refusal must preserve exact English-source fallback and wrapping");
    } else {
        g_player.favorWithNations[NAT_Pirate] = HAVEN_HOSTILE_FAVOR_BELOW;
        const std::string expected = WrappedLiteral(g_textHavenPlunder, 48);
        SpeakToPirateCaptain(1);
        Require(Package3C::Messages().size() == 1, "haven-plunder refusal must show one MessageBox");
        Require(Package3C::Messages()[0].text == expected,
                "haven-plunder refusal must preserve exact English-source fallback and wrapping");
    }
    Require(Package3C::Messages()[0].pirateModelPresent,
            "L4/L5 refusal must have the fake captain model before MessageBox");
    Require(Package3C::PirateSceneBegins() == 1 && Package3C::PirateSceneEnds() == 1,
            "L4/L5 refusal must balance Begin/End pirate-captain scene helpers");
    Require(Package3C::PirateModelPresentAtMessage() == 1,
            "L4/L5 refusal must capture the non-null model at MessageBox entry");
    Require((g_cityStats[1].flags & CF_Cooldown) == 0,
            "L4/L5 refusal must not invent a cooldown mutation");
}

const char kLetterOfMarqueBase[] =
    "I am pleased to offer a Letter of Marque which authorizes you to plunder and sink the ships "
    "of our enemies!";
const char kLetterOfMarquePardon[] =
    " A discreet payment of @NUM gold pieces will allow us to forgive your previous "
    "offenses against the @NATIONALITY crown.\n 'That seems reasonable.'\n 'I'll pass.'\n";
const char kLetterOfMarquePurchase[] =
    " The cost of this valuable document is a mere @NUM gold pieces.\n 'That seems "
    "reasonable.'\n 'I'll pass.'";

void RequireLetterFormatStateUnchanged(int gold, short promotion, short favor, int logCount) {
    Require(g_player.stock[GT_Gold] == gold, "letter text formatting must not change player gold");
    Require(g_player.promotions[NAT_English] == promotion,
            "letter text formatting must not change the player's promotion");
    Require(g_player.favorWithNations[NAT_English] == favor,
            "letter text formatting must not change national favor");
    Require(Package3C::AddedLogEvents() == logCount,
            "letter text formatting must not append a gameplay event");
}

void TestGovernorLetterNegativeFavor() {
    ResetWorld();
    g_player.stock[GT_Gold] = 12345;
    g_player.promotions[NAT_English] = 2;
    g_player.favorWithNations[NAT_English] = -2;
    const int beforeGold = g_player.stock[GT_Gold];
    const short beforePromotion = g_player.promotions[NAT_English];
    const short beforeFavor = g_player.favorWithNations[NAT_English];
    const int beforeLogs = Package3C::AddedLogEvents();

    bool utf8Published = false;
    const int cost = GovernorTestFormatLetterOfMarque(250, -2, NAT_English, &utf8Published, false);
    Require(utf8Published, "negative-favor Letter of Marque must publish the staged Russian UTF-8 chain");
    Require(cost == 2000, "negative favor must replace the offer cost with 1000 gold per disfavor point");

    const std::string expected =
        FormatExpectedLiteral(kLetterOfMarqueBase) +
        FormatExpected(kLetterOfMarquePardon,
                       {Utf8FormatArgument::Number(2000),
                        Utf8FormatArgument::ListIndex(static_cast<std::size_t>(NAT_English))});
    Require(std::string(g_strBuffer) == WrapExpectedUtf8(expected, 48),
            "negative-favor C05 output must match the complete typed chain after production WordWrap(48, 0)");
    Require(std::string(g_strBuffer).find("Небольшая сумма") != std::string::npos &&
            std::string(g_strBuffer).find("английской короны") != std::string::npos,
            "O30 must use the real Russian dynamic translation and the English-nationality list entry");
    Require(std::string(g_strBuffer).find("Звучит разумно.") != std::string::npos &&
            std::string(g_strBuffer).find("Посмею отказаться.") != std::string::npos,
            "O30 must preserve both translated choice lines and their order");
    RequireLetterFormatStateUnchanged(beforeGold, beforePromotion, beforeFavor, beforeLogs);
}

void TestGovernorLetterPositiveFavor() {
    ResetWorld();
    g_player.stock[GT_Gold] = 12345;
    g_player.promotions[NAT_English] = 2;
    g_player.favorWithNations[NAT_English] = 1;
    const int beforeGold = g_player.stock[GT_Gold];
    const short beforePromotion = g_player.promotions[NAT_English];
    const short beforeFavor = g_player.favorWithNations[NAT_English];
    const int beforeLogs = Package3C::AddedLogEvents();

    bool utf8Published = false;
    const int cost = GovernorTestFormatLetterOfMarque(1000, 1, NAT_English, &utf8Published, false);
    Require(utf8Published, "positive-favor Letter of Marque must publish the staged Russian UTF-8 chain");
    Require(cost == 750, "positive favor must subtract 250 gold per favor point from the initial cost");

    const std::string expected =
        FormatExpectedLiteral(kLetterOfMarqueBase) +
        FormatExpected(kLetterOfMarquePurchase, {Utf8FormatArgument::Number(750)}) + "\n";
    Require(std::string(g_strBuffer) == WrapExpectedUtf8(expected, 48),
            "positive-favor C05 output must include O31 and the raw trailing newline before production wrapping");
    std::string positiveText(g_strBuffer);
    positiveText.erase(std::remove(positiveText.begin(), positiveText.end(), '\n'), positiveText.end());
    Require(positiveText.find("Цена этого замечательного документа будет всего 750 золотых.") !=
                std::string::npos,
            "O31 must retain its Russian catalogue wording and Number substitution across production wrapping");
    Require(std::string(g_strBuffer).find("'Разумное предложение.'") != std::string::npos &&
            std::string(g_strBuffer).find("'Нет, я воздержусь.'") != std::string::npos,
            "O31 must preserve both Russian catalogue choices in their original order");
    RequireLetterFormatStateUnchanged(beforeGold, beforePromotion, beforeFavor, beforeLogs);
}

void TestGovernorLetterZeroCost() {
    ResetWorld();
    bool utf8Published = false;
    const int cost = GovernorTestFormatLetterOfMarque(250, 1, NAT_English, &utf8Published, false);
    Require(utf8Published, "zero-cost Letter of Marque must still publish the staged chain");
    Require(cost == 0, "one favor point must reduce a 250-gold offer to zero");
    const std::string expected = FormatExpectedLiteral(kLetterOfMarqueBase) + "\n";
    Require(std::string(g_strBuffer) == WrapExpectedUtf8(expected, 48),
            "zero-cost C05 output must omit O31 but retain the raw trailing newline");
    Require(std::string(g_strBuffer).find("замечательного документа") == std::string::npos,
            "zero cost must continue to suppress the Russian O31 purchase sentence");
}

void TestGovernorLetterCostClamp() {
    ResetWorld();
    bool utf8Published = false;
    const int cost = GovernorTestFormatLetterOfMarque(9000, 0, NAT_English, &utf8Published, false);
    Require(utf8Published, "clamped Letter of Marque must publish the staged chain");
    Require(cost == 5000, "positive-favor branch must clamp the offer cost to 5000 gold");
    const std::string expected =
        FormatExpectedLiteral(kLetterOfMarqueBase) +
        FormatExpected(kLetterOfMarquePurchase, {Utf8FormatArgument::Number(5000)}) + "\n";
    Require(std::string(g_strBuffer) == WrapExpectedUtf8(expected, 48),
            "clamped offer text must show the clamped Number value and preserve the trailing newline");
}

void TestGovernorLetterNonRussianLegacyPath() {
    ResetWorld();
    g_textFormatter.m_language = LANGUAGE_ENGLISH_US;

    g_strBuffer[0] = '\0';
    g_textFormatter.SetText(kLetterOfMarqueBase);
    g_textFormatter.AppendText(kLetterOfMarquePurchase, 750);
    std::strcat(g_strBuffer, "\n");
    WordWrap(48, 0);
    const std::string expectedLegacy(g_strBuffer);

    g_strBuffer[0] = '\0';
    bool utf8Published = true;
    const int cost = GovernorTestFormatLetterOfMarque(1000, 1, NAT_English, &utf8Published, false);
    Require(cost == 750, "non-Russian legacy path must preserve the positive-favor cost");
    Require(!utf8Published, "non-Russian text must use the existing legacy formatter path");
    Require(Package3CUtf8FallbackLogCount() == 0,
            "non-Russian legacy formatting must not report a UTF-8 staging failure");
    Require(std::string(g_strBuffer) == expectedLegacy,
            "non-Russian chain must replay the original SetText/AppendText/newline/WordWrap sequence");
}

void TestGovernorLetterWholeLegacyFallback() {
    ResetWorld();
    g_player.stock[GT_Gold] = 23456;
    g_player.promotions[NAT_English] = 3;
    g_player.favorWithNations[NAT_English] = 1;
    const int beforeGold = g_player.stock[GT_Gold];
    const short beforePromotion = g_player.promotions[NAT_English];
    const short beforeFavor = g_player.favorWithNations[NAT_English];
    const int beforeLogs = Package3C::AddedLogEvents();

    // Force FormatUtf8Literal to reject O29, then restore the normal token
    // prefix before Publish replays the complete legacy formatter sequence.

    g_strBuffer[0] = '\0';
    g_textFormatter.SetText(kLetterOfMarqueBase);
    g_textFormatter.AppendText(kLetterOfMarquePurchase, 750);
    std::strcat(g_strBuffer, "\n");
    WordWrap(48, 0);
    const std::string expectedLegacy(g_strBuffer);

    g_strBuffer[0] = '\0';
    bool utf8Published = true;
    const int cost = GovernorTestFormatLetterOfMarque(1000, 1, NAT_English, &utf8Published, true);
    Require(cost == 750, "legacy replay must not change the calculated positive-favor cost");
    Require(!utf8Published, "the injected UTF-8 formatting failure must force complete legacy replay");
    Require(Package3CUtf8FallbackLogCount() == 1,
            "a failed C05 UTF-8 chain must report exactly one atomic fallback");
    Require(std::string(g_strBuffer) == expectedLegacy,
            "C05 fallback must replay base SetText, O31 AppendText, raw newline, and WordWrap exactly once");
    RequireLetterFormatStateUnchanged(beforeGold, beforePromotion, beforeFavor, beforeLogs);
}

void Run(const std::string& name) {
    if (name == "typed_catalogue_keys") return TestTypedCatalogueKeys();
    if (name == "chain_whole_fallback") return TestTownUtf8ChainWholeFallback();
    if (name == "governor_letter_negative_favor") return TestGovernorLetterNegativeFavor();
    if (name == "governor_letter_positive_favor") return TestGovernorLetterPositiveFavor();
    if (name == "governor_letter_zero_cost") return TestGovernorLetterZeroCost();
    if (name == "governor_letter_cost_clamp") return TestGovernorLetterCostClamp();
    if (name == "governor_letter_whole_legacy_fallback") return TestGovernorLetterWholeLegacyFallback();
    if (name == "governor_letter_non_russian_legacy_path") return TestGovernorLetterNonRussianLegacyPath();
    if (name == "gossip_villain_a") return TestNearbyVillainBranchA();
    if (name == "gossip_villain_b") return TestNearbyVillainBranchB();
    if (name == "gossip_no_match_buffer") return TestNearbyVillainNoMatchLeavesBuffer();
    if (name == "gossip_goods_prices") return TestGoodsPricesAndIndices();
    if (name == "gossip_upgrade_set_append") return TestUpgradeSetAppendComposition();
    if (name == "gossip_daughter_branches") return TestDaughterBranches();
    if (name == "L1_indian_no_help") return TestIndianChiefRefusalCooldown(0, 0, g_textIndianNoHelp, "L1 IndianNoHelp");
    if (name == "L2_indian_no_risk") return TestIndianChiefRefusalCooldown(1, 0, g_textIndianNoRisk, "L2 IndianNoRisk");
    if (name == "L3_indian_cruel") return TestIndianChiefRefusalCooldown(2, -1, g_textIndianCruel, "L3 IndianCruel");
    if (name == "L4_pirate_hunter_refusal") return TestPirateRefusal("pirate_hunter_refusal");
    if (name == "L5_haven_plunder_refusal") return TestPirateRefusal("haven_plunder_refusal");
    if (name == "L6_active_pirate_captain_control") return TestActivePirateCaptainControl();
    if (name == "L7_abbot_no_help") return TestAbbotRefusalCooldown();
    if (name == "pirate_captain_cooldown") return TestPirateCaptainCooldown();
    if (name == "mayor_governor_delivery") return TestMayorGovernorDelivery();
    if (name == "abbot_amnesty") return TestAbbotAmnesty();
    throw std::runtime_error("unknown Package 3C scenario: " + name);
}
} // namespace

int main(int argc, char** argv) {
    try {
        if (argc != 2) throw std::runtime_error("expected exactly one Package 3C scenario name");
        Initialize();
        Run(argv[1]);
        std::cout << "Package 3C scenario passed: " << argv[1] << "\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Package 3C scenario failed: " << error.what() << "\n";
        return 1;
    }
}
