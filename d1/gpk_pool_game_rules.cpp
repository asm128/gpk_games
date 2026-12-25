#include "gpk_pool_game_update.h"

usng ::gpk::get_value_namep, ::gpk::get_enum_namep, ::gpk::failed;
GPK_USING_TYPEINT();

sttc	::gpk::err_t	handleContactBall		(::d1p::SPoolGame & pool, cnst ::d1p::SArgsBall eventArgs, ::gpk::apobj<::d1p::SEventPool> & outputEvents) { 
	cnst ::d1p::SArgsBall::SContactBall	& eventData = eventArgs.Event.ContactBall; 
	info_printf("Ball: %i, Ball B : %i.", eventData.BallA, eventData.BallB); 
	::d1p::STurnInfo			& turnInfo				= pool.TurnHistory[eventArgs.Turn];
	if(turnInfo.FirstContact || eventData.BallA) 
		rtrn 0;

	::d1p::SArgsBall				firstContactEventArgs	= eventArgs;
	turnInfo.FirstContact	= eventData.BallB;
	firstContactEventArgs.Event.FirstContact.Ball	= eventData.BallB;
	gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_BALL_EVENT, ::d1p::BALL_EVENT_FirstContact, firstContactEventArgs));	// Report first ball hit

	if(0 == eventArgs.Turn && pool.FirstTurn())
		gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_Break, firstContactEventArgs));	// Report break
	else if(pool.MatchState.Flags.StrippedChosen) {
		cnst ::gpk::b8_t					isBallStripped		= eventData.BallB > 8;
		cnst ::gpk::b8_t					isTeamStripped		= turnInfo.Team == pool.MatchState.Flags.TeamStripped;
		if(8 == eventData.BallB) {
			if(false == pool.MatchState.PocketedAll(turnInfo.Team)) {
				gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_FOUL, turnInfo.Foul = ::d1p::FOUL_Wrong_ball_first, firstContactEventArgs));	// Report wrong ball
				turnInfo.Continues	= false;
			}
		}
		else if(isBallStripped != isTeamStripped) {
			gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_FOUL, turnInfo.Foul = ::d1p::FOUL_Wrong_ball_first, firstContactEventArgs));	// Report wrong ball
			turnInfo.Continues	= false;
		}
	}
	rtrn 0;
}

sttc	::gpk::err_t	handleContactPocket		(::d1p::SPoolGame & pool, cnst ::d1p::SArgsBall eventArgs, ::gpk::apobj<::d1p::SEventPool> & outputEvents) { cnst ::d1p::SArgsBall::SContactPocket	& eventData = eventArgs.Event.ContactPocket	; (void)pool; (void)eventArgs; (void)outputEvents; info_printf("Ball: %i, Pocket : %i.", eventData.Ball,  eventData.Pocket	); rtrn 0; }
sttc	::gpk::err_t	handleContactCushion	(::d1p::SPoolGame & pool, cnst ::d1p::SArgsBall eventArgs, ::gpk::apobj<::d1p::SEventPool> & outputEvents) { cnst ::d1p::SArgsBall::SContactCushion	& eventData = eventArgs.Event.ContactCushion; (void)pool; (void)eventArgs; (void)outputEvents; info_printf("Ball: %i, Cushion: %i.", eventData.Ball,  eventData.Cushion); rtrn 0; }
sttc	::gpk::err_t	handleFall				(::d1p::SPoolGame & pool, cnst ::d1p::SArgsBall eventArgs, ::gpk::apobj<::d1p::SEventPool> & outputEvents) { cnst ::d1p::SArgsBall::SFall				& eventData = eventArgs.Event.Fall			; (void)pool; (void)eventArgs; (void)outputEvents; info_printf("Ball: %i.", eventData.Ball); rtrn 0; }
sttc	::gpk::err_t	handleJump				(::d1p::SPoolGame & pool, cnst ::d1p::SArgsBall eventArgs, ::gpk::apobj<::d1p::SEventPool> & outputEvents) { cnst ::d1p::SArgsBall::SJump				& eventData = eventArgs.Event.Jump			; (void)pool; (void)eventArgs; (void)outputEvents; info_printf("Ball: %i.", eventData.Ball); rtrn 0; }
sttc	::gpk::err_t	handleFirstContact		(::d1p::SPoolGame & pool, cnst ::d1p::SArgsBall eventArgs, ::gpk::apobj<::d1p::SEventPool> & outputEvents) { cnst ::d1p::SArgsBall::SFirstContact		& eventData = eventArgs.Event.FirstContact	; (void)pool; (void)eventArgs; (void)outputEvents; info_printf("Ball: %i.", eventData.Ball); rtrn 0; }
sttc	::gpk::err_t	handlePocketed			(::d1p::SPoolGame & pool, cnst ::d1p::SArgsBall eventArgs, ::gpk::apobj<::d1p::SEventPool> & outputEvents) { 
	cnst ::d1p::SArgsBall::SPocketed	& eventData		= eventArgs.Event.Pocketed; 
	info_printf("Ball: %i, Pocket : %i.", eventData.Ball,  eventData.Pocket); 

	::d1p::STurnInfo			& turnInfo				= pool.TurnHistory[eventArgs.Turn];
	::d1p::SMatchState			& matchState			= pool.MatchState;
	::d1p::SMatchFlags			& matchFlags			= matchState.Flags;
	::d1p::STeamInfo			& teamInfo				= matchState.TeamInfo;

	switch(eventData.Ball) {
	case 0: {
		gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_FOUL, turnInfo.Foul = ::d1p::FOUL_Cue_ball_scratch, eventArgs));	// Report scratch
		turnInfo.Continues		= false;
		break;
	}
	case 8: {
		turnInfo.Continues		= false;

		if(eventArgs.Turn) {
			::d1p::SArgsMatchEvent		argsMatch				= {eventArgs, };
			if(false == pool.MatchState.PocketedAll(turnInfo.Team)) // the team didn't pocket all of its balls 
				argsMatch.Reason		= ::d1p::MATCH_RESULT_LOST_Eight_ball_pocketed;
			else if(turnInfo.Foul || (1 & matchState.Pocketed)) // Foul during eight ball 
				argsMatch.Reason		= ::d1p::MATCH_RESULT_LOST_Eight_ball_foul;
			else if(::d1p::pocketedAny(turnInfo.Pocketed, matchState.TeamToBallType(turnInfo.Team))) 
				argsMatch.Reason		= ::d1p::MATCH_RESULT_LOST_Eight_ball_not_on_last_stroke;
			else {
				cnst ::gpk::u0_t				lastPocket				= turnInfo.Team ? teamInfo.LastPocketTeam1 : teamInfo.LastPocketTeam0;
				if(lastPocket != eventData.Pocket) 
					argsMatch.Reason		= ::d1p::MATCH_RESULT_LOST_Eight_ball_wrong_pocket;
			}
			if(argsMatch.Reason) {
				gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_Lost, argsMatch));	// Report player won
				matchFlags.GameOver		= 1;
			}
		}
		break;
	}
	dflt:
		cnst ::gpk::b8_t					isStrippedBall			= eventData.Ball > 8;
		cnst ::gpk::b8_t					noFoul					= ::d1p::FOUL_None == turnInfo.Foul;
		if(0 == matchFlags.StrippedChosen) {
			matchFlags.StrippedChosen	= 1;
			cnst ::gpk::u0_t				teamStripped			= ::gpk::u0_t(isStrippedBall ? turnInfo.Team : (turnInfo.Team ? 0 : 1));
			matchFlags.TeamStripped	= teamStripped;
			gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_StrippedAssigned, teamStripped));	// Report player won
			turnInfo.Continues		= noFoul;
		}
		else {
			cnst ::gpk::b8_t					isStrippedTeam			= matchFlags.TeamStripped == turnInfo.Team;
			cnst ::gpk::b8_t					isTeamBall				= isStrippedTeam == isStrippedBall;
			if(isTeamBall && pool.MatchState.PocketedAll(turnInfo.Team)) {
				(turnInfo.Team ? teamInfo.LastPocketTeam1 : teamInfo.LastPocketTeam0)	= eventData.Pocket;
			}
			turnInfo.Continues		= noFoul && one_if(turnInfo.Continues || isTeamBall);
		}
		break;
	}
	turnInfo.SetPocketed(eventData.Ball);
	gpk_necs(pool.BallEventHistory.push_back(eventArgs));
	rtrn 0; 
}
sttc	::gpk::err_t	handleFOUL				(::d1p::SPoolGame & pool, cnst ::gpk::SEventView<::d1p::FOUL> & foulEvent, ::gpk::apobj<::d1p::SEventPool> & /*outputEvents*/) { 
	info_printf("%s", ::gpk::get_value_namep(foulEvent.Type));
	cnst ::d1p::SArgsBall			* argsBall				= (cnst ::d1p::SArgsBall*)foulEvent.Data.begin(); 
	pool.MatchState.Flags.NotInHand			= 0;
	pool.MatchState.Flags.InHandAnywhere	= one_if(argsBall->Turn);
	rtrn 0;
}

sttc	::gpk::err_t	handleBALL_EVENT		(::d1p::SPoolGame & pool, cnst ::gpk::SEventView<::d1p::BALL_EVENT> & ballEvent, ::gpk::apobj<::d1p::SEventPool> & outputEvents) { 
	info_printf("%s", ::gpk::get_value_namep(ballEvent.Type));
	cnst ::d1p::SArgsBall		& argsBall				= *(cnst ::d1p::SArgsBall*)ballEvent.Data.begin(); 
	switch(ballEvent.Type) { 
	case d1p::BALL_EVENT_ContactBall	: rtrn handleContactBall		(pool, argsBall, outputEvents);
	case d1p::BALL_EVENT_ContactPocket	: rtrn handleContactPocket	(pool, argsBall, outputEvents);
	case d1p::BALL_EVENT_ContactCushion	: rtrn handleContactCushion	(pool, argsBall, outputEvents);
	case d1p::BALL_EVENT_Pocketed		: rtrn handlePocketed			(pool, argsBall, outputEvents);
	case d1p::BALL_EVENT_Fall			: rtrn handleFall				(pool, argsBall, outputEvents);
	case d1p::BALL_EVENT_Jump			: rtrn handleJump				(pool, argsBall, outputEvents);
	case d1p::BALL_EVENT_FirstContact	: rtrn handleFirstContact		(pool, argsBall, outputEvents);
	dflt:
		gpk_warning_unhandled_event(ballEvent); 
		break;
	} 
	rtrn 0; 
}

sttc	::gpk::err_t	handleMATCH_EVENT		(::d1p::SPoolGame & pool, cnst ::gpk::SEventView<::d1p::MATCH_EVENT> & childEvent, ::gpk::apobj<::gpk::SEvent<::d1p::POOL_EVENT>> & outputEvents) { 
	info_printf("%s", ::gpk::get_value_namep(childEvent.Type));
	switch(childEvent.Type) { 
	case d1p::MATCH_EVENT_StrippedAssigned	: break;
	case d1p::MATCH_EVENT_Break				: break;
	case d1p::MATCH_EVENT_MatchEnd			: 
		pool.MatchState.Flags.GameOver	= true;
		break;
	case d1p::MATCH_EVENT_MatchStart		: {
		cnst ::d1p::STurnInfo			newTurn					= {{(::gpk::u3_t)::gpk::timeCurrentInMs()}, 0, pool.ActivePlayer(), pool.ActiveTeam()};
		cnst ::d1p::SArgsMatchEvent	argsMatch				= {pool.MatchState.TotalSeconds, (::gpk::u1_t)pool.TurnHistory.push_back(newTurn)};
		gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_TurnStart, argsMatch));
		break;
	}
	case d1p::MATCH_EVENT_TurnStart			: 
		if(pool.MatchState.IsPocketed(0))
			pool.ResetCueBall();
		break;
	case d1p::MATCH_EVENT_TurnEnd			: {
		cnst ::d1p::SArgsMatchEvent	* cnst argsMatchIn		= (cnst ::d1p::SArgsMatchEvent*)childEvent.Data.begin();
		cnst ::d1p::STurnInfo			& turnInfo				= pool.Turn(argsMatchIn->ArgsBall);
		::d1p::debugPrintTurnInfo  (turnInfo);
		::d1p::debugPrintMatchState(pool.MatchState);
		if(pool.MatchState.Flags.GameOver)
			gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_MatchEnd, pool.MatchState));	// Report match end
		else if(false == pool.MatchState.IsPocketed(8)) 
			gpk_necs(pool.AdvanceTurn(outputEvents)); 
		else {
			::d1p::SArgsMatchEvent		argsMatchOut	= {pool.MatchState.TotalSeconds, argsMatchIn->ArgsBall.Turn};
			if(turnInfo.Foul) {
				argsMatchOut.Reason		= ::d1p::MATCH_RESULT_LOST_Eight_ball_foul;
				gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_Lost, argsMatchOut));	// Report player lost
			}
			else {
				argsMatchOut.Reason		= argsMatchIn->ArgsBall.Turn ? ::d1p::MATCH_RESULT_WON_Eight_ball_last_shot : ::d1p::MATCH_RESULT_WON_Eight_ball_first_shot;
				gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_Won, argsMatchOut));	// Report player won
			}
		}
		break;
	}
	case d1p::MATCH_EVENT_Lost				: 
	case d1p::MATCH_EVENT_Won				: 
		pool.MatchState.Flags.GameOver	= 1;
		gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_MatchEnd, pool.MatchState));	// Report turn end for player
		break;
	dflt: 
		gpk_warning_unhandled_event(childEvent); 
		break; 
	} 
	rtrn 0; 
}


sttc	::gpk::err_t	endTurn					(::d1p::SPoolGame & pool, ::gpk::apobj<::d1p::SEventPool> & outputEvents) { // we need to change the state to be inactive
	::d1p::SMatchState			& matchState			= pool.MatchState;
	::d1p::SMatchFlags			& turnState				= matchState.Flags;
	turnState.PhysicsActive	= false;
	{
		::d1p::STurnInfo			& activeTurn			= pool.ActiveTurn();
		activeTurn.Time.Ended	= ::gpk::timeCurrentInMs();
		cnst d1p::SArgsMatchEvent	argsMatch				= {pool.MatchState.TotalSeconds, ::gpk::u1_t(pool.TurnHistory.size() - 1)};
		gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_TurnEnd, argsMatch));	// Report turn end for player
	}
	rtrn 1;
}

// Checks if the balls are still moving
sttc	::gpk::err_t	endTurnIfNeeded			(::d1p::SPoolGame & pool, ::gpk::apobj<::d1p::SEventPool> & outputEvents) {
	::d1p::SMatchState			& matchState			= pool.MatchState;
	::gpk::b8_t						playStillActive			= false;
	for(::gpk::u2_t iBall = 0; iBall < matchState.CountBalls && false == playStillActive; ++iBall) 
		playStillActive			= playStillActive || pool.Engine.IsPhysicsActive(pool.Entities.Balls[iBall]);

	::d1p::SMatchFlags			& turnState				= matchState.Flags;
	if(playStillActive) { // physics still active, wait before ending the turn
		turnState.PhysicsActive = playStillActive;
		rtrn 0;
	}

	if(turnState.PhysicsActive) 
		rtrn ::endTurn(pool, outputEvents);

	rtrn 0;
}

sttc	::gpk::err_t	matchStart				(::d1p::SPoolGame & pool, ::gpk::apobj<::d1p::SEventPool> & outputEvents) {
	gpk_necs(::d1p::poolGamePhysicsUpdate(pool, outputEvents, 2));
	outputEvents.clear();

	::d1p::SMatchState		& matchState			= pool.MatchState;
	matchState.TimeStart	= ::gpk::timeCurrentInMs();
	matchState.TotalSeconds	= 0;
	gpk_necs(::gpk::eventEnqueueChild(outputEvents, ::d1p::POOL_EVENT_MATCH_EVENT, ::d1p::MATCH_EVENT_MatchStart, matchState));	// This will likely trigger a TurnStart event.
	rtrn 0;
}

::gpk::err_t			d1p::evaluateTurnProgress(::d1p::SPoolGame & pool, ::gpk::apobj<::d1p::SEventPool> & outputEvents, ::gpk::u2_t eventOffset) { 
	if(pool.MatchState.Flags.GameOver)
		rtrn 0;

	::gpk::b8_t						processEvents;
	if(pool.TurnHistory.size())
		gpk_necs(processEvents = ::endTurnIfNeeded(pool, outputEvents));
	else {	// this means that we need to start the match as the game has just reset and there is no active turn record for the current player.
		gpk_necs(::matchStart(pool, outputEvents));	// it is also a good opportunity to generate events reporting the start of the game.
		processEvents			= true;
	}

	if(false == processEvents && false == pool.MatchState.Flags.PhysicsActive)
		rtrn 0;

	outputEvents.for_each([&pool, &outputEvents](cnst ::gpk::pobj<::d1p::SEventPool> & _eventToProcess) { 
		cnst ::d1p::SEventPool		& eventToProcess		= *_eventToProcess;
		info_printf("%s", ::gpk::get_value_namep(eventToProcess.Type));
		switch(eventToProcess.Type) {
		case ::d1p::POOL_EVENT_FOUL       : rtrn ::d1p::eventExtractAndHandle<::d1p::FOUL       >(eventToProcess, [&pool, &outputEvents](auto ev){ gpk_necs(::handleFOUL       (pool, ev, outputEvents)); rtrn 0; } ); 
		case ::d1p::POOL_EVENT_BALL_EVENT : rtrn ::d1p::eventExtractAndHandle<::d1p::BALL_EVENT >(eventToProcess, [&pool, &outputEvents](auto ev){ gpk_necs(::handleBALL_EVENT (pool, ev, outputEvents)); rtrn 0; } ); 
		case ::d1p::POOL_EVENT_MATCH_EVENT: rtrn ::d1p::eventExtractAndHandle<::d1p::MATCH_EVENT>(eventToProcess, [&pool, &outputEvents](auto ev){ gpk_necs(::handleMATCH_EVENT(pool, ev, outputEvents)); rtrn 0; } ); 
		dflt: 
			gpk_warning_unhandled_event(eventToProcess); 
			rtrn 0;
		}
	}, eventOffset);

	rtrn 0;
}