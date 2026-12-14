#pragma once
#include <cstdint>

/**
 * Various types of functionality that can be enabled or disabled in the StaticConfiguration.
 */
enum class Feature : std::uint64_t
{
    Default = 0,

    /**
     * Right toolbar in MainWindow. 
     */
    RightToolBar = 1u << 0,

    /**
     * Show the Unigine nodes on main scene and let a user to manipulate them.
     * Also show the side menu for objects of the Unigine node.
     */
    UnigineNodeLabels = 1u << 1,

    /**
     * Show the route builder widget in the build scenario mode.
     */
    RouteBuilder = 1u << 2,

    /**
     *  Show the failures menu in the right toolbar.
     */
    RightToolbarFailures = 1u << 3,

    /**
     *  Show the situations menu in the right toolbar.
     */
    RightToolbarSituations = 1u << 4,

    /**
     *  Show the tilting button in the right toolbar.
     */
     RightToolbarTilting = 1u << 5,

    /**
     *  Hide the replay mode in Startup wizard.
     */
    HideReplyMode = 1u << 6,

    /**
     * Show the resave scenarios button in the scenario selection wizard page.
     */
    ShowResaveButton = 1u << 7,

    /**
     * Show a message about the loading errors/warnings after the start.
     */
    ShowLoadingWarnings = 1u << 8,

    /**
     * Show a button in main menu to save the current states into a file in the world's root dir.
     * Also enables the loading that file as the initial for just created scenarios.
     */
    AllowInitialSwitchStates = 1u << 9,

    /**
    * Do not reset switch states to initial at the start of the scenario.Should not be used in
    * release as trains will split on switch if switch state not consistent with scenario train.
    */
    SkipInitialSwitchStates = 1u << 10,

    /**
     * Do not show a message about mismatched vehicle numbers when loading a scenario with a
     * train for which incorrect vehicle numbers are set.
     */
    SkipTrainNumbersCheck = 1u << 11,
};
