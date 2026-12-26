#include "doctest_compatibility.h"

#include "cachyos/disk.hpp"

#include "gucc/logger.hpp"
#include "gucc/testing/command_stub.hpp"

#include <memory>
#include <string>
#include <string_view>

#include <fmt/compile.h>
#include <fmt/format.h>
#include <spdlog/sinks/callback_sink.h>
#include <spdlog/spdlog.h>

using cachyos::installer::RootPartitionSelection;
using cachyos::installer::supports_swapfile;
using gucc::utils::testing::ScopedCommandStub;

using namespace std::string_literals;
using namespace std::string_view_literals;

TEST_CASE("swapfile support of the root filesystem")
{
    auto callback_sink = std::make_shared<spdlog::sinks::callback_sink_mt>([](const spdlog::details::log_msg&) { });
    auto logger        = std::make_shared<spdlog::logger>("default", callback_sink);
    spdlog::set_default_logger(logger);
    gucc::logger::set_logger(logger);

    ScopedCommandStub stub;
    const auto on_disk = [&stub](std::string_view fstype) {
        stub.on_prefix("lsblk -d "s, {.output = fmt::format(FMT_COMPILE(R"({{"blockdevices":[{{"name":"/dev/sda2","type":"part","fstype":"{}"}}]}})"), fstype)});
    };

    SECTION("formatted: the chosen filesystem counts, not the old one")
    {
        RootPartitionSelection root{.device = "/dev/sda2", .fstype = "btrfs", .mkfs_command = "mkfs.btrfs -f", .mount_opts = {}, .format_requested = true};
        on_disk("ext4"sv);
        CHECK_FALSE(supports_swapfile(root));
        root.fstype = "ext4";
        CHECK(supports_swapfile(root));
    }
    SECTION("kept: the filesystem on the partition counts")
    {
        const RootPartitionSelection root{.device = "/dev/sda2", .fstype = "skip", .mkfs_command = {}, .mount_opts = {}, .format_requested = false};
        SECTION("btrfs")
        {
            on_disk("btrfs"sv);
            CHECK_FALSE(supports_swapfile(root));
        }
        SECTION("zfs")
        {
            on_disk("zfs_member"sv);
            CHECK_FALSE(supports_swapfile(root));
        }
        SECTION("ext4")
        {
            on_disk("ext4"sv);
            CHECK(supports_swapfile(root));
        }
    }
}
