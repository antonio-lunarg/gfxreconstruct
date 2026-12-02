#include <gtest/gtest.h>

#include "verify-gfxr.h"

#include <algorithm>
#include <numeric>

/**
 * The secondary-draw-twice app records one render pass that executes its secondary command buffer twice. The draw
 * stage counts each vkCmdExecuteCommands as a draw, so --isolate-draw-calls begins an instance for each execute.
 */
TEST(IsolateDrawCalls, ReplayBeginsAnInstanceForEachExecute)
{
    const char*                    test_name = "secondary-draw-twice";
    const std::vector<std::string> counted   = { "vkCmdBeginRenderPass", "vkCmdExecuteCommands" };

    ASSERT_NO_FATAL_FAILURE(capture_app(test_name));

    std::map<std::string, uint32_t> baseline;
    ASSERT_NO_FATAL_FAILURE(replay_and_count_recapture(test_name, {}, "_replay_baseline", counted, baseline));
    std::map<std::string, uint32_t> with_option;
    ASSERT_NO_FATAL_FAILURE(
        replay_and_count_recapture(test_name, { "--isolate-draw-calls" }, "_replay_option", counted, with_option));

    // Without more than one execute per render pass there is nothing to split.
    ASSERT_GT(baseline["vkCmdExecuteCommands"], baseline["vkCmdBeginRenderPass"]);

    EXPECT_EQ(with_option["vkCmdExecuteCommands"], baseline["vkCmdExecuteCommands"]);
    EXPECT_EQ(with_option["vkCmdBeginRenderPass"], baseline["vkCmdExecuteCommands"]);
}

/**
 * The draw stage leaves the instances it begins in the app's command buffer. --isolate-draw-calls also builds the
 * render pass stage, which gives each of those instances a queue submit of its own.
 */
TEST(IsolateDrawCalls, ReplaySubmitsAtMostOneInstancePerCall)
{
    const char* test_name = "secondary-draw-twice";

    ASSERT_NO_FATAL_FAILURE(capture_app(test_name));

    std::vector<uint32_t> baseline;
    ASSERT_NO_FATAL_FAILURE(
        replay_and_count_render_passes_per_submit(test_name, {}, "_instances_per_submit_baseline", baseline));
    std::vector<uint32_t> with_option;
    ASSERT_NO_FATAL_FAILURE(replay_and_count_render_passes_per_submit(
        test_name, { "--isolate-draw-calls" }, "_instances_per_submit_option", with_option));

    // Without the instances that the draw stage adds, one instance per submit says nothing about the chain.
    ASSERT_GT(std::accumulate(with_option.begin(), with_option.end(), 0u),
              std::accumulate(baseline.begin(), baseline.end(), 0u));

    EXPECT_EQ(*std::max_element(with_option.begin(), with_option.end()), 1u);
}

/**
 * Both options together build the chain of --isolate-draw-calls, because that chain already holds the render pass
 * stage.
 */
TEST(IsolateDrawCalls, ReplayWithBothOptionsIsolatesDrawCalls)
{
    const char*                    test_name = "secondary-draw-twice";
    const std::vector<std::string> counted   = { "vkCmdBeginRenderPass" };

    ASSERT_NO_FATAL_FAILURE(capture_app(test_name));

    std::map<std::string, uint32_t> draw_calls;
    ASSERT_NO_FATAL_FAILURE(
        replay_and_count_recapture(test_name, { "--isolate-draw-calls" }, "_replay_draw_calls", counted, draw_calls));
    std::map<std::string, uint32_t> both;
    ASSERT_NO_FATAL_FAILURE(replay_and_count_recapture(
        test_name, { "--isolate-render-passes", "--isolate-draw-calls" }, "_replay_both", counted, both));

    ASSERT_GT(draw_calls["vkCmdBeginRenderPass"], 0u);
    EXPECT_EQ(both["vkCmdBeginRenderPass"], draw_calls["vkCmdBeginRenderPass"]);
}
