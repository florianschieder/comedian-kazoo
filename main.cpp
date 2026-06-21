#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <filesystem>
#include <format>
#include <iostream>
#include <optional>
#include <random>
#include <vector>
#include <ranges>

#include <Windows.h>


unsigned int getRandomNumber(unsigned int upperBound)
{
    using mt19937_t = std::mt19937::result_type;
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_int_distribution<mt19937_t> dist6(0, upperBound);
    return dist6(rng);
}


unsigned int tellDigitFromChar(char ch)
{
    if (ch >= 48 && ch <= 57) {
        return ch - 48;
    }
    throw std::runtime_error(
        std::format("'{}' is out of range '0'..'9'",
                    ch));
}


class Asset {
private:
    std::filesystem::path path;
    int priority;


    /**
     * Calculate the assets' priority.
     *
     * Negative priorities shall be considered invalid, i.e. if the asset logic
     * detects an inappropriate asset, it bubbles a negative value.
     *
     * The fallback asset has always zero priority.
     *
     * CAUTION: calculatePriority is based on global state (random numbers)! It
     * may only be called once!
     */
    int calculatePriority()
    {
        if (this->isFallback()) {
            return 0;
        }

        constexpr unsigned int PRIORITY_GAP = 1000;

        // Possible season specific assets (e.g. December-specific Christmas
        // assets) get a possibly higher priority.
        if (this->isMonthBound() && this->monthMatchesToday()) {
            return getRandomNumber(PRIORITY_GAP + 300);
        }

        // Every other asset gets a random priority less than
        // the maximum season specific asset.
        if (this->canPlayAnytime()) {
            return getRandomNumber(PRIORITY_GAP);
        }

        // Every other asset is filtered out.
        return -1;
    }

public:
    Asset(std::filesystem::path path)
    {
        this->path = path;
        this->priority = this->calculatePriority();
    }

    int getPriority() const
    {
        return this->priority;
    }

    std::string toDebugRepresentation() const
    {
        return std::format(
            "Asset(path={}, priority={})",
            this->path.string(),
            this->getPriority());
    }

    bool isFallback() const
    {
        return this->path.filename().string() == "fallback.wav";
    }

    bool canPlayAnytime() const
    {
        return this->path.filename().string()[0] == 'g';
    }

    bool isMonthBound() const
    {
        return this->path.filename().string()[0] == 'm';
    }

    int tellMonth() const
    {
        if (this->isMonthBound()) {
            const auto& filename = this->path.filename().string();
            return
                tellDigitFromChar(filename[1]) * 10
                + tellDigitFromChar(filename[2]);
        }
        throw std::runtime_error("can't tell month from non-month-bound instance");
    }

    bool monthMatchesToday() const
    {
        time_t timestamp = time(&timestamp);
        struct tm datetime = *localtime(&timestamp);
        return (datetime.tm_mon + 1) == tellMonth();
    }

    void play() const
    {
        PlaySound(this->path.c_str(),
                  GetModuleHandle(NULL),
                  SND_FILENAME);
    }
};

std::filesystem::path tellAssetPath()
{
    namespace fs = std::filesystem;
    WCHAR path[MAX_PATH];
    GetModuleFileNameW(NULL, path, MAX_PATH);
    const auto whereAmI = fs::path(path).parent_path();
    return fs::path(whereAmI / "assets");
}

std::vector<Asset> collectAssets()
{
    namespace fs = std::filesystem;

    auto assets =
        fs::directory_iterator(tellAssetPath())
        | std::views::transform(
            [](const auto& directoryEntry) {
                return Asset(directoryEntry.path());
            })
        | std::views::filter(
            [](const auto& asset) {
                return asset.getPriority() >= 0;
            })
        | std::ranges::to<std::vector>();

    std::sort(assets.begin(),
              assets.end(),
              [](const auto& lhs, const auto& rhs) {
                  return lhs.getPriority() >= rhs.getPriority();
              });

    return assets;
}

void printDebugOutput(const std::vector<Asset>& assets)
{
    std::cout << "COMEDIAN KAZOO DEBUG MODE, playing all random assets "
              << "with debug information..."
              << std::endl;

    for (const auto& asset : assets) {
        std::cout << "Playing " << asset.toDebugRepresentation() << "..."
                  << std::endl;
        asset.play();
    }

    std::cout << "Goodbye." << std::endl;
}

int wWinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPWSTR lpCmdLine,
    int nShowCmd)
{
    try {
        const auto assets = collectAssets();
        if (assets.size() > 0) {
            assets[0].play();
        }
    }
    catch (const std::exception& e) {
        MessageBoxA(
            GetDesktopWindow(),
            e.what(),
            "Comedian Kazoo",
            MB_OK | MB_ICONERROR);
    }
    return EXIT_SUCCESS;
}
