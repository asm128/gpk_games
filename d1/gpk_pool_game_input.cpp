#include "gpk_pool_game_update.h"

usng ::gpk::get_value_namep, ::gpk::get_enum_namep, ::gpk::failed;
GPK_USING_TYPEINT();

sttc	::gpk::err_t	shootCueBall			(::d1p::SPoolGame & pool, cnst ::d1p::SStickControl & activeStick, ::gpk::u1_t activeStickEntity)		{
	::gpk::SEngine					& engine				= pool.Engine;
	::d1p::STurnInfo			& activeTurn			= pool.ActiveTurn();
	activeTurn.Time.Shoot		= ::gpk::timeCurrentInMs();
	activeTurn.StickControl		= activeStick;
	::gpk::quatf32					stickOrientation		= {0, 0, 0, 1}; 
	pool.GetStickOrientation(stickOrientation);
	::gpk::n3f2_t						velocity				= {activeStick.Velocity, 0, 0}; 
	velocity					= stickOrientation.RotateVector(velocity);
	engine.SetVelocity(pool.Entities.Balls[0], velocity);
	if(velocity.y)
		engine.Integrator.Flags[engine.Entities[pool.Entities.Balls[0]].RigidBody].Falling = true;

	engine.SetHidden(activeStickEntity, true);
	pool.MatchState.Flags.NotInHand	= 1;
	::d1p::debugPrintStickControl(activeTurn.StickControl);
	rtrn 1;
}

// This switches the turn state so the aiming mode gets disabled 
sttc	::gpk::err_t	processEventShoot		(::d1p::SPoolGame & pool, ::gpk::apobj<::d1p::SEventPool> & /*outputEvents*/)											{ 
	cnst d1p::SStickControl			& activeStick			= pool.ActiveStick();
	if (activeStick.Velocity <= 0) 
		rtrn 0;

	::gpk::u1_t						activeStickEntity		= pool.ActiveStickEntity();
	gpk_necs(::shootCueBall(pool, activeStick, activeStickEntity));
	rtrn 1;
}

sttc	::gpk::err_t	processEventForce		(::d1p::SPoolGame & pool, cnst ::d1p::SArgsPlayerInput & stickEvent, ::gpk::apobj<::d1p::SEventPool> & /*outputEvents*/)	{ 
	info_printf("%s", ::gpk::get_value_namep(stickEvent.Direction));
	::gpk::f2_t							directionMultiplier		= 1;
	switch(stickEvent.Direction) { 
	dflt						: gpk_warning_unhandled_value(stickEvent.Direction); break; 
	case ::gpk::AXIS_ORIGIN		: 
		pool.SetStickVelocity(stickEvent.Value); 
		break;
	case ::gpk::AXIS_X_NEGATIVE	: 
		directionMultiplier			= -1;
	case ::gpk::AXIS_X_POSITIVE	: 
		pool.AddStickVelocity(stickEvent.Value * directionMultiplier); 
		break; 
	}
	rtrn 0;
}

sttc	::gpk::err_t	processEventMove		(::d1p::SPoolGame & /*pool*/, cnst ::d1p::SArgsPlayerInput & stickEvent, ::gpk::apobj<::d1p::SEventPool> & /*outputEvents*/)	{ 
	info_printf("%s", ::gpk::get_value_namep(stickEvent.Direction));
	::gpk::f2_t							directionMultiplier		= 1;
	switch(stickEvent.Direction) { 
	dflt						: gpk_warning_unhandled_value(stickEvent.Direction); break; 
	case ::gpk::AXIS_ORIGIN		: break;
	case ::gpk::AXIS_X_NEGATIVE	: 
		directionMultiplier			= -1;
	case ::gpk::AXIS_X_POSITIVE	: 
		break;
	case ::gpk::AXIS_Y_NEGATIVE	: 
		directionMultiplier			= -1;
	case ::gpk::AXIS_Y_POSITIVE	: 
		break;
	}
	rtrn 0;
}

sttc	::gpk::err_t	processEventTurn		(::d1p::SPoolGame & pool, cnst ::d1p::SArgsPlayerInput & stickEvent, ::gpk::apobj<::d1p::SEventPool> & /*outputEvents*/)	{ 
	info_printf("%s", ::gpk::get_value_namep(stickEvent.Direction));
	::gpk::f2_t							directionMultiplier		= 1;
	switch(stickEvent.Direction) { 
	dflt						: gpk_warning_unhandled_value(stickEvent.Direction); break; 
	//case ::gpk::AXIS_ORIGIN		: pool.ActiveStick().Angle = stickEvent.Value; break;
	case ::gpk::AXIS_X_NEGATIVE	: 
		directionMultiplier			= -1;
	case ::gpk::AXIS_X_POSITIVE	: {
		pool.ActiveStick().Angle	+= stickEvent.Value * directionMultiplier;
		::d1p::SStickControl			& activeStick			= pool.ActiveStick();
		while(activeStick.Angle >= ::gpk::math_2pi)
			activeStick.Angle -= (::gpk::f2_t)::gpk::math_2pi;
		while(activeStick.Angle <= -::gpk::math_2pi)
			activeStick.Angle += (::gpk::f2_t)::gpk::math_2pi;

		cnst ::gpk::s2_t					activeStickEntity		= pool.ActiveStickEntity();
		cnst ::gpk::u2_t					stickRigidBodyId		= pool.Engine.Entities[activeStickEntity].RigidBody;
		::gpk::SBodyCenter				& stickRigidBody		= pool.Engine.Integrator.Centers[stickRigidBodyId];
		stickRigidBody.Orientation.AddScaled({0, stickEvent.Value * directionMultiplier, 0}, 1).Normalize();
		pool.Engine.Integrator.Flags[stickRigidBodyId].UpdatedTransform = false;
	}
		break;
	case ::gpk::AXIS_Y_NEGATIVE	: 
		directionMultiplier			= -1;
	case ::gpk::AXIS_Y_POSITIVE	: {
		cxpr ::gpk::f2_t					angleLimitY				= ::gpk::f2_t(::gpk::math_pi_2 * .99);
		::d1p::SStickControl			& activeStick			= pool.ActiveStick();
		::gpk::f2_t							angleY					= stickEvent.Value * directionMultiplier;
#if defined(GPK_DEBUG_ENABLED)
		if(activeStick.Pitch + angleY < -angleLimitY)
			angleY						= (-angleLimitY) - activeStick.Pitch;
#else
		if(activeStick.Pitch + angleY < 0)
			angleY						= -activeStick.Pitch;
#endif
		if((activeStick.Pitch + angleY) > angleLimitY)
			angleY						= angleLimitY - activeStick.Pitch;

		activeStick.Pitch			+= angleY;

		cnst ::gpk::s2_t					activeStickEntity		= pool.ActiveStickEntity();
		cnst ::gpk::u2_t					stickRigidBodyId		= pool.Engine.Entities[activeStickEntity].RigidBody;
		::gpk::SBodyCenter				& stickRigidBody		= pool.Engine.Integrator.Centers[stickRigidBodyId];
		(stickRigidBody.Orientation *= ::gpk::quatf32{}.CreateFromAxisAngle({0, 0, 1}, -angleY).Normalize()).Normalize();
		pool.Engine.Integrator.Flags[stickRigidBodyId].UpdatedTransform = false;
	}
		break;
	}
	rtrn 0;
}

sttc	::gpk::err_t	processEventBall	(::d1p::SPoolGame & pool, cnst ::d1p::SArgsPlayerInput & moveEvent, ::gpk::apobj<::d1p::SEventPool> & /*outputEvents*/)	{ 
	info_printf("%s", ::gpk::get_value_namep(moveEvent.Direction));
	cnst ::d1p::SMatchState		& matchState		= pool.MatchState;
	rwws_if(pool.MatchState.Flags.NotInHand);

	::gpk::f2_t							directionMultiplier	= 1;
	cnst ::d1p::SPoolBoard			& boardInfo			= matchState.Board;
	switch(moveEvent.Direction) { 
	dflt						: gpk_warning_unhandled_value(moveEvent.Direction); break; 
	case ::gpk::AXIS_ORIGIN		: break;
	case ::gpk::AXIS_X_NEGATIVE	: 
		directionMultiplier			= -1;
	case ::gpk::AXIS_X_POSITIVE	: {
		::gpk::n3f2_t					cueBallPosition			= {};
		gpk_necs(pool.GetBallPosition(0, cueBallPosition));	// store the original position
		cnst ::gpk::n3f2_t				targetPosition			= cueBallPosition + ::gpk::n3f2_t{moveEvent.Value * directionMultiplier};
		if(targetPosition.x > d1p::headStringX(boardInfo) && 0 == matchState.Flags.InHandAnywhere)
			break;

		cnst ::gpk::f2_t						tableLimits				= boardInfo.Table.PlayingSurface.x * .5f - boardInfo.BallRadius;
		if(targetPosition.x >= tableLimits || targetPosition.x <= -tableLimits)
			break;

		gpk_necs(pool.SetBallPosition(0, targetPosition));	// store the original position
		::gpk::apod<::gpk::SContact>	contacts;
		gpk_necs(::gpk::collisionDetect(pool.Engine, matchState.TotalSeconds, contacts));
		::gpk::u2_t						cueBallEntity			= pool.EntityToBall(0);
		if(contacts.size() > (::gpk::u2_t)contacts.find([cueBallEntity](cnst ::gpk::SContact & contact) { rtrn contact.EntityA == cueBallEntity; }, 0)) {
			gpk_necs(pool.SetBallPosition(0, cueBallPosition));	// store the original position
			break;
		}
		break;
	}
	case ::gpk::AXIS_Y_NEGATIVE	: 
		directionMultiplier			= -1;
	case ::gpk::AXIS_Y_POSITIVE	:  {
		::gpk::n3f2_t					cueBallPosition			= {};
		gpk_necs(pool.GetBallPosition(0, cueBallPosition));	// store the original position
		cnst ::gpk::n3f2_t				targetPosition			= cueBallPosition + ::gpk::n3f2_t{0, 0, moveEvent.Value * directionMultiplier};

		cnst ::gpk::f2_t						tableLimits				= boardInfo.Table.PlayingSurface.y * .5f - boardInfo.BallRadius;
		if(targetPosition.z >= tableLimits || targetPosition.z <= -tableLimits)
			break;

		gpk_necs(pool.SetBallPosition(0, targetPosition));	// store the original position
		::gpk::apod<::gpk::SContact>	contacts;
		gpk_necs(::gpk::collisionDetect(pool.Engine, matchState.TotalSeconds, contacts));
		::gpk::u2_t						cueBallEntity			= pool.EntityToBall(0);
		if(contacts.size() > (::gpk::u2_t)contacts.find([cueBallEntity](cnst ::gpk::SContact & contact) { rtrn contact.EntityA == cueBallEntity; }, 0)) {
			gpk_necs(pool.SetBallPosition(0, cueBallPosition));	// store the original position
			break;
		}
		break;
	}
	}
	rtrn 0;
}

sttc	::gpk::err_t	processInputEvent		(::d1p::SPoolGame & pool, cnst ::d1p::SEventPlayer & stickEvent, ::gpk::apobj<::d1p::SEventPool> & outputEvents)		{ 
	if(pool.MatchState.Flags.PhysicsActive)
		rtrn 0;

	switch(stickEvent.Type) {
	case ::d1p::PLAYER_INPUT_Ball	: rtrn ::processEventBall (pool, *(cnst ::d1p::SArgsPlayerInput*)stickEvent.Data.begin(), outputEvents);
	case ::d1p::PLAYER_INPUT_Move	: rtrn ::processEventMove (pool, *(cnst ::d1p::SArgsPlayerInput*)stickEvent.Data.begin(), outputEvents);
	case ::d1p::PLAYER_INPUT_Turn	: rtrn ::processEventTurn (pool, *(cnst ::d1p::SArgsPlayerInput*)stickEvent.Data.begin(), outputEvents);
	case ::d1p::PLAYER_INPUT_Force	: rtrn ::processEventForce(pool, *(cnst ::d1p::SArgsPlayerInput*)stickEvent.Data.begin(), outputEvents);
	case ::d1p::PLAYER_INPUT_Shoot	: rtrn ::processEventShoot(pool, outputEvents); // once the shoot has been initiated, the stick controls deactivate until the play ends. 
	dflt: 
		gpk_warning_unhandled_event(stickEvent); 
		break; 
	}
	rtrn 0;
}

::gpk::err_t			d1p::processInputEvents		(::d1p::SPoolGame & pool, ::gpk::view<cnst ::d1p::SEventPlayer> inputEvents, ::gpk::apobj<::d1p::SEventPool> & outputEvents)		{ 
	for(::gpk::u2_t iEvent = 0; iEvent < inputEvents.size(); ++iEvent) 
		gpk_necs(::processInputEvent(pool, inputEvents[iEvent], outputEvents));

	rtrn 0;
}
