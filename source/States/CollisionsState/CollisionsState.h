/*
 * VUEngine Showcase
 *
 * © Jorge Eremiev <jorgech3@gmail.com> and Christian Radke <c.radke@posteo.de>
 *
 * For the full copyright and license information, please view the LICENSE file
 * that was distributed with this source code.
 */

#ifndef COLLISIONS_STATE_H_
#define COLLISIONS_STATE_H_

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// INCLUDES
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

#include <ShowcaseState.h>

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' DECLARATION
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

/// Class AnimationSchemesState
///
/// Inherits from ShowcaseState
///
/// Implements a game state to showcase how actor's body and state machine work.
dynamic_singleton class CollisionsState : ShowcaseState
{
	/// Process an event that the instance is listen for.
	/// @param eventFirer: ListenerObject that signals the event
	/// @param eventCode: Code of the firing event
	/// @return False if the listener has to be removed; true to keep it
	override bool onEvent(ListenerObject eventFirer, uint16 eventCode);

	/// Prepares the object to enter this state.
	/// @param owner: Object that is entering in this state
	override void enter(ListenerObject owner);

	/// Updates the object in this state.
	/// @param owner: Object that is in this state
	override void execute(ListenerObject owner);

	/// Prepares the object to exit this state.
	/// @param owner: Object that is exiting this state
	override void exit(ListenerObject owner);

	/// Prepares the object to become active in this state.
	/// @param owner: Object that is in this state
	override void resume(ListenerObject owner);

	/// Process the provided user input.
	/// @param userInput: Struct with the current user input information
	override void processUserInput(const UserInput* userInput);

	/// Show the state's controls.
	override void showControls();

	/// Show the state's revelant stuff.
	override void showStuff();

	/// Show the state's explanation.
	override void showExplanation();

	/// Show the state's additional details.
	override void showAdditionalDetails();
}

#endif
