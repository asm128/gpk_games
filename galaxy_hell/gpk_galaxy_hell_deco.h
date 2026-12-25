#include "gpk_particle.h"
#include "gpk_array_static.h"
#include "gpk_font.h"
#include "gpk_apod_range.h"
#include "gpk_apod_n2.h"

#ifndef GPK_GALAXY_HELL_DECO_H_293874239874
#define GPK_GALAXY_HELL_DECO_H_293874239874

namespace ghg 
{
	struct SStars	{
		::gpk::an2f32		Position			= {};
		::gpk::af2_t		Speed				= {};
		::gpk::af2_t		Brightness			= {};

		::gpk::s2_t					Reset				(::gpk::n2u1_t targetSize, ::gpk::u1_t starCount = 128)	{
			if(0 == targetSize.y || 0 == targetSize.x) 
				return 0;
			Speed		.resize(starCount);
			Brightness	.resize(starCount);
			Position	.resize(starCount);
			for(::gpk::u2_t iStar = 0; iStar < Brightness.size(); ++iStar) {
				Speed		[iStar]		= ::gpk::f2_t(16 + (rand() % 64));
				Brightness	[iStar]		= ::gpk::f2_t(1.0 / RAND_MAX * rand());
				Position	[iStar].y	= ::gpk::f2_t(rand() % targetSize.y);
				Position	[iStar].x	= ::gpk::f2_t(rand() % targetSize.x);
			}
			return 0;
		}

		::gpk::s2_t					Update				(::gpk::n2u1_t targetSize, ::gpk::f2_t secondsLastFrame)	{
			stacxpr	::gpk::f3_t			randUnit			= 1.0 / RAND_MAX;
			for(::gpk::u2_t iStar = 0; iStar < Brightness.size(); ++iStar) {
				::gpk::n2f2_t			& starPos			= Position[iStar];
				::gpk::f2_t					& starSpeed			= Speed[iStar];
				starPos.y			+= starSpeed * secondsLastFrame;
				Brightness[iStar]	= ::gpk::f2_t(randUnit * rand());
				if(starPos.y >= targetSize.y) {
					starSpeed			= ::gpk::f2_t(16 + (rand() % 64)) * .1f;
					starPos.y			= 0;
				}
				if(starPos.x >= targetSize.x) {
					starSpeed			= ::gpk::f2_t(16 + (rand() % 64)) * .1f;
					starPos.y			= 0;
				}
			}
			return 0;
		}
	};

	struct SDebris	{
		::gpk::af2_t		Brightness			= {};
		::gpk::SParticles3	Particles			= {};
		
		::gpk::s2_t					Remove				(::gpk::s2_t iParticle)	{
			Brightness.remove_unordered(iParticle);
			return Particles.Remove(iParticle);
		}

		::gpk::s2_t					Create				(const ::gpk::n3f2_t & position, const ::gpk::n3f2_t & direction, ::gpk::f2_t speed, ::gpk::f2_t brightness)	{
			Particles.Create(position, direction, speed);
			return Brightness.push_back(brightness);
		}

		::gpk::s2_t					SpawnSpherical		(::gpk::u2_t countDebris, const ::gpk::n3f2_t & position, ::gpk::f2_t speedDebris, ::gpk::f2_t brightness)	{
			stacxpr	::gpk::f3_t			randUnit			= ::gpk::math_2pi / RAND_MAX;
			for(::gpk::u2_t iDebris = 0; iDebris < countDebris; ++iDebris) {
				::gpk::n3f2_t									direction			= {0, 1, 0};
				direction.RotateX(rand() * randUnit);
				direction.RotateY(rand() * randUnit);
				direction.Normalize();
				Create(position, direction, speedDebris, brightness);
			}
			return 0;
		}

		::gpk::s2_t					SpawnDirected		(::gpk::u2_t countDebris, ::gpk::f3_t noiseFactor, const ::gpk::n3f2_t & direction, const ::gpk::n3f2_t & position, ::gpk::f2_t speedDebris, ::gpk::f2_t brightness)	{
			stacxpr	::gpk::f3_t			randUnit			= ::gpk::math_2pi / RAND_MAX;
			for(::gpk::u2_t iDebris = 0; iDebris < countDebris; ++iDebris) {
				::gpk::n3f2_t									finalDirection		= {0, 1, 0};
				finalDirection.RotateX(rand() * randUnit);
				finalDirection.RotateY(rand() * randUnit);
				finalDirection.Normalize();
				Create(position, ::gpk::interpolate_linear(direction, finalDirection, noiseFactor), speedDebris, brightness);
			}
			return 0;
		}

		::gpk::s2_t					Update				(::gpk::f2_t secondsLastFrame)	{
			Particles.IntegrateSpeed(secondsLastFrame);
			for(::gpk::u2_t iShot = 0; iShot < Particles.Position.size(); ++iShot) {
				::gpk::f2_t					& speed				= Particles.Speed		[iShot];
				::gpk::f2_t					& brightness 		= Brightness			[iShot];
				brightness			-= secondsLastFrame;
				if(0 > brightness)
					Remove(iShot);
				else 
					speed				-= secondsLastFrame * ((0 > speed) ? (rand() % 16) * 5 : (rand() % 16));
			}
			return 0;
		}
	};


#pragma pack(push, 1)
	struct STriColor {
		::gpk::u2_t			Min;
		::gpk::u2_t			Mid;
		::gpk::u2_t			Max;
	};
	struct SScoreParticle {
		::gpk::s2_t				Score;
		::gpk::f2_t				Brightness;
		::gpk::u0_t				IndexColor;
	};
#pragma pack(pop)

	struct SScoreParticles {
		::gpk::apod<::ghg::SScoreParticle>			Scores		= {};
		::gpk::SParticles3							Particles	= {};
		::gpk::array_static<::ghg::STriColor, 256>	Palette		= {{0xFF00FF00, 0xFFFFEE11, 0xFFFF0000}, };

		::gpk::s2_t								Remove				(::gpk::s2_t iParticle)	{
			Scores.remove_unordered(iParticle);
			return Particles.Remove(iParticle);
		}

		::gpk::s2_t								Create				(const ::gpk::n3f2_t & position, const ::gpk::n3f2_t & direction, ::gpk::f2_t speed, const ::ghg::SScoreParticle & score)	{
			Particles.Create(position, direction + (direction * (score.Score * .0001)), speed);
			return Scores.push_back(score);
		}

		::gpk::s2_t								Update				(::gpk::f2_t secondsLastFrame)	{
			Particles.IntegrateSpeed(secondsLastFrame);
			for(::gpk::u2_t iShot = 0; iShot < Particles.Position.size(); ++iShot) {
				::ghg::SScoreParticle		& particle			= Scores[iShot];
				::gpk::f2_t						& brightness 		= particle.Brightness;
				brightness				-= secondsLastFrame;
				if(0 >= brightness)
					Remove(iShot);
				else {
					::gpk::f2_t						& speed				= Particles.Speed[iShot];
					if(speed > 0)
						speed					-= secondsLastFrame;// * ((0 > speed) ? (rand() % 16) * 5 : (rand() % 16));
					else
						Remove(iShot);
				}
			}
			return 0;
		}
	};

	struct SExplosion {
		::gpk::s2_t							IndexMesh;
		::gpk::s2_t							IndexImage;
		::gpk::arangeu16				Slices;
		::gpk::SParticles3				Particles;

		::gpk::s2_t								Remove				(::gpk::u2_t iSlice)			{
			Particles.Remove(iSlice);
			return Slices.remove_unordered(iSlice);
		}
		::gpk::s2_t								Update				(::gpk::f2_t secondsLastFrame)	{
			Particles.IntegrateSpeed(secondsLastFrame);
			for(::gpk::u2_t iSlice = 0; iSlice < Particles.Speed.size(); ++iSlice) {
				::gpk::f2_t								& speed				= Particles.Speed[iSlice];
				//speed							-= secondsLastFrame * (rand() % 16);
				speed							-= secondsLastFrame * ((0 > speed) ? (rand() % 16) * 5 : (rand() % 16));
				if (speed < -30)
					Remove(iSlice--);
			}
			return 0;
		}
	};

		// Deco elements don't affect any relevant game variables. ie. they only use the game state as constants
	struct SDecoState {
		::ghg::SStars					Stars							= {};
		::ghg::SDebris					Debris							= {};
		::ghg::SScoreParticles			ScoreParticles					= {};
		::gpk::aobj<::ghg::SExplosion>	Explosions						= {};

		::gpk::f3_t							AnimationTime					= 0;

		::gpk::SRasterFontManager		FontManager						= {};
	};

	::gpk::error_t					decoExplosionAdd	(::gpk::aobj<::ghg::SExplosion> & explosions, ::gpk::s2_t indexMesh, ::gpk::s2_t indexImage, ::gpk::u2_t triangleCount, const ::gpk::n3f2_t &collisionPoint, ::gpk::f3_t debrisSpeed);
	::gpk::error_t					decoUpdate			(::ghg::SDecoState & decoState, ::gpk::f3_t secondsLastFrame, ::gpk::f3_t relativeSpeed, const ::gpk::n2u1_t & screenMetrics);
}

#endif // GPK_GALAXY_HELL_DECO_H_293874239874
