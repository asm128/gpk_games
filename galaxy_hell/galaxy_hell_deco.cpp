#include "gpk_galaxy_hell_deco.h"
#include "gpk_noise.h"

static constexpr ::gpk::s2_t		MAX_SLICE_TRIANGLES		= 32;

::gpk::s2_t							ghg::decoExplosionAdd	(::gpk::aobj<::ghg::SExplosion> & explosions, ::gpk::s2_t indexMesh, ::gpk::s2_t indexImage, ::gpk::u2_t triangleCount, const ::gpk::n3f2_t &collisionPoint, ::gpk::f3_t debrisSpeed) {
	::ghg::SExplosion				newExplosion			= {};
	newExplosion.IndexMesh		= indexMesh;
	newExplosion.IndexImage		= indexImage;
	for(::gpk::u2_t iTriangle = 0; iTriangle < triangleCount; ) {
		const	::gpk::u2_t				sliceTriangleCount		= ::gpk::min((::gpk::u2_t)(::gpk::noise1DBase(explosions.size() * triangleCount + iTriangle + 1) % MAX_SLICE_TRIANGLES), (::gpk::u2_t)(triangleCount - iTriangle));
		newExplosion.Slices.push_back({(::gpk::u1_t)iTriangle, (::gpk::u1_t)sliceTriangleCount});
		iTriangle					+= sliceTriangleCount;

		::gpk::n3f2_t			direction				= {0, 1, 0};
		direction.RotateX(rand() * (::gpk::math_2pi / RAND_MAX));
		direction.RotateY(rand() * (::gpk::math_2pi / RAND_MAX));
		direction.RotateZ(rand() * (::gpk::math_2pi / RAND_MAX));
		direction.Normalize();
		newExplosion.Particles.Create(collisionPoint, direction, (::gpk::f2_t)debrisSpeed);
	}
	for(::gpk::u2_t iExplosion = 0; iExplosion < explosions.size(); ++iExplosion) {
		::ghg::SExplosion				& explosion				= explosions[iExplosion];
		if(0 == explosion.Slices.size()) {
			explosion					= newExplosion;
			return iExplosion;
		}
	}
	return explosions.push_back(newExplosion);
}

::gpk::error_t				ghg::decoUpdate			(::ghg::SDecoState & decoState, ::gpk::f3_t secondsLastFrame, ::gpk::f3_t relativeSpeed, const ::gpk::n2<::gpk::u1_t> & screenMetrics)		{
	// Update background stars
	decoState.Stars			.Update(screenMetrics, (::gpk::f2_t)secondsLastFrame);
	decoState.ScoreParticles.Update((::gpk::f2_t)secondsLastFrame);
	decoState.Debris		.Update((::gpk::f2_t)secondsLastFrame);

	// Create and update random debris traveling in the wind
	const ::gpk::s2_t											randDebris			= rand();
	decoState.Debris.Create({200.0f, ((randDebris % 2) ? -1.0f : 1.0f) * (randDebris % 400), ((randDebris % 3) ? -1.0f : 1.0f) * (randDebris % 400)}, {-1, 0, 0}, 400, 2);
	for(::gpk::u2_t iParticle = 0; iParticle < decoState.Debris.Particles.Position.size(); ++iParticle)
		decoState.Debris.Particles.Position[iParticle].x	-= (::gpk::f2_t)(relativeSpeed * secondsLastFrame);

	// Update explosions 
	for(::gpk::u2_t iExplosion = 0; iExplosion < decoState.Explosions.size(); ++iExplosion) {
		::ghg::SExplosion			& explosion			= decoState.Explosions[iExplosion];
		explosion.Update((::gpk::f2_t)secondsLastFrame);
		for(::gpk::u2_t iParticle = 0; iParticle < explosion.Particles.Position.size(); ++iParticle)
			explosion.Particles.Position[iParticle].x	-= (::gpk::f2_t)(relativeSpeed * secondsLastFrame);
	}

	return 0;
}
