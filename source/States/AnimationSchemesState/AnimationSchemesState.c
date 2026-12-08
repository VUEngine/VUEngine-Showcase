/*
 * VUEngine Showcase
 *
 * © Jorge Eremiev <jorgech3@gmail.com> and Christian Radke <c.radke@posteo.de>
 *
 * For the full copyright and license information, please view the LICENSE file
 * that was distributed with this source code.
 */

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// INCLUDES
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

#include <string.h>

#include <BgmapTextureManager.h>
#include <TileSet.h>
#include <I18n.h>
#include <Languages.h>
#include <Mem.h>
#include <Printer.h>
#include <PrintingSprite.h>
#include <Singleton.h>
#include <SpriteManager.h>
#include <Texture.h>
#include <DisplayUnit.h>
#include <VirtualList.h>
#include <VirtualNode.h>

#include "AnimationSchemesState.h"

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' MACROS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

// This is a hack: 
#define PRINTABLE_BGMAP_AREA	1792

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' DATA
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

enum AnimationSchemes
{
	kAnimationsNoneStart = 0,
	kAnimationsNotSharedTexture,
	kAnimationsSharedTexture,
	kAnimationsMultiframeTexture,

	kAnimationsNoneEnd
};

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' PUBLIC METHODS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::execute(ListenerObject owner)
{
	Base::execute(this, owner);

	if(this->showAdditionalDetails)
	{
		AnimationSchemesState::showCharMemory(this);
	}

	AnimationSchemesState::showBgmapMemory(this);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::processUserInput(const UserInput* userInput)
{
	AnimationSchemesState::playSoundEffects(this, userInput);

	if(K_LL & userInput->releasedKey)
	{
		if(kAnimationsNoneStart >= --this->animationScheme)
		{
			this->animationScheme = kAnimationsNoneEnd - 1;
		}

		AnimationSchemesState::show(this, true);
	}
	else if(K_LR & userInput->releasedKey)
	{
		if(kAnimationsNoneEnd <= ++this->animationScheme)
		{
			this->animationScheme = kAnimationsNoneStart + 1;
		}

		AnimationSchemesState::show(this, true);
	}
	
	/*
	 * Non affine sprites cannot be rotated, but can be mirrored vertically 
	 * and horizontally through this->spriteRotation.
	 */
	if(K_RU & userInput->releasedKey)
	{
		this->spriteRotation.x = __I_TO_FIXED(255);
	}
	else if(K_RD & userInput->releasedKey)
	{
		this->spriteRotation.x = 0;
	}
	else if(K_RL & userInput->releasedKey)
	{
		this->spriteRotation.y = __I_TO_FIXED(255);
	}
	else if(K_RR & userInput->releasedKey)
	{
		this->spriteRotation.y = 0;
	}

	Sprite animatedSprite = Sprite::safeCast(VirtualList::getDataAtIndex(this->animatedSprites, 1));
		
	if(!isDeleted(animatedSprite))
	{
		Sprite::setRotation(animatedSprite, &this->spriteRotation);
	}

	Base::processUserInput(this, userInput);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::showControls()
{
	Printer::text(__TILE_SELECT_BUTTON, __SCREEN_WIDTH_IN_TILES - 1, __SCREEN_HEIGHT_IN_TILES - 1, NULL);
	Printer::text(__TILE_R_D_PAD_DOWN, __SCREEN_WIDTH_IN_TILES - 4, __SCREEN_HEIGHT_IN_TILES - 1, NULL);
	Printer::text(__TILE_R_D_PAD_UP, __SCREEN_WIDTH_IN_TILES - 5, __SCREEN_HEIGHT_IN_TILES - 1, NULL);
	Printer::text(__TILE_R_D_PAD_RIGHT, __SCREEN_WIDTH_IN_TILES - 6, __SCREEN_HEIGHT_IN_TILES - 1, NULL);
	Printer::text(__TILE_R_D_PAD_LEFT, __SCREEN_WIDTH_IN_TILES - 7, __SCREEN_HEIGHT_IN_TILES - 1, NULL);
	Printer::text(__TILE_L_D_PAD_RIGHT, __SCREEN_WIDTH_IN_TILES - 10, __SCREEN_HEIGHT_IN_TILES - 1, NULL);
	Printer::text(__TILE_L_D_PAD_LEFT, __SCREEN_WIDTH_IN_TILES - 11, __SCREEN_HEIGHT_IN_TILES - 1, NULL);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::showStuff()
{
	this->spriteRotation = (Rotation){0, 0, 0};

	AnimationSchemesState::removeSprites(this);
	AnimationSchemesState::createSprites(this);

	AnimationSchemesState::showHeader(this);
	AnimationSchemesState::showControls(this);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::showExplanation()
{
	int16 y = 3;
	Printer::text(I18n::getText(I18n::getInstance(), kStringConceptsSubtitle), 2, y++, "DefaultBold");
	Printer::text(I18n::getText(I18n::getInstance(), kStringAnimationsLabel), 2, y++, NULL);
	y++;
	Printer::text(I18n::getText(I18n::getInstance(), kStringOtherConceptsSubtitle), 2, y++, "DefaultBold");
	Printer::text(I18n::getText(I18n::getInstance(), kStringLinkedListsLabel), 2, y++, NULL);
	y++;
	Printer::text(I18n::getText(I18n::getInstance(), kStringClassesSubtitle), 2, y++, "DefaultBold");
	Printer::text("*Sprite", 2, y++, NULL);
	Printer::text("VirtualList", 2, y++, NULL);
	Printer::text("VirtualNode", 2, y++, NULL);
	y++;
	Printer::text(I18n::getText(I18n::getInstance(), kStringMethodsSubtitle), 2, y++, "DefaultBold");
	Printer::text("AnimationSchemesState", 2, y++, NULL);
	Printer::text("::execute*", 2, y++, NULL);
	Printer::text("::createSprites", 2, y++, NULL);
	Printer::text("::removeSprites", 2, y++, NULL);
	y++;

	if(kAnimationsMultiframeTexture != this->animationScheme)
	{
		Printer::text(I18n::getText(I18n::getInstance(), kStringSpecsSubtitle), 2, y++, "DefaultBold");
		Printer::text("PunkSprite*Spec", 2, y++, NULL);
	}

	y = 3;
	Printer::text(I18n::getText(I18n::getInstance(), kStringAnimationSubtitle), 28, y++, "DefaultBold");
	
	switch(this->animationScheme)
	{
		case kAnimationsNotSharedTexture:

			Printer::text(I18n::getText(I18n::getInstance(), kStringNotSharedLabel), 28, y++, NULL);
			break;

		case kAnimationsSharedTexture:

			Printer::text(I18n::getText(I18n::getInstance(), kStringSharedLabel), 28, y++, NULL);
			break;

		case kAnimationsMultiframeTexture:

			Printer::text(I18n::getText(I18n::getInstance(), kStringMultiframeLabel), 28, y++, NULL);
			break;
	}

	Printer::text(I18n::getText(I18n::getInstance(), kStringBgmapMemoryLabel), 28, 18, NULL);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::showAdditionalDetails()
{
	if(!isDeleted(this->animatedSprites))
	{
		int16 y = 3;

		Printer::text(I18n::getText(I18n::getInstance(), kStringAnimationSubtitle), 28, y++, "DefaultBold");
		
		switch(this->animationScheme)
		{
			case kAnimationsNotSharedTexture:

				Printer::text(I18n::getText(I18n::getInstance(), kStringNotSharedLabel), 28, y++, NULL);
				break;

			case kAnimationsSharedTexture:

				Printer::text(I18n::getText(I18n::getInstance(), kStringSharedLabel), 28, y++, NULL);
				break;

			case kAnimationsMultiframeTexture:

				Printer::text(I18n::getText(I18n::getInstance(), kStringMultiframeLabel), 28, y++, NULL);
				break;
		}

		switch(this->animationScheme)
		{
			case kAnimationsNotSharedTexture:

				y = 8;
				Printer::text(I18n::getText(I18n::getInstance(), kStringNotSharedTextureLabel), 2, y, NULL);
				y += 6;
				break;

			case kAnimationsSharedTexture:
	
				y = 8;
				Printer::text(I18n::getText(I18n::getInstance(), kStringSharedTextureLabel), 2, y, NULL);
				y += 6;
				break;

			case kAnimationsMultiframeTexture:

				y = 3;
				Printer::text(I18n::getText(I18n::getInstance(), kStringMultiframeTextureLabel), 2, y, NULL);
				y += 3;
				break;
		}

		y++;

		if(kAnimationsMultiframeTexture == this->animationScheme)
		{
			y++;
		}
		else
		{
			y = 17;
		}

		Printer::text(I18n::getText(I18n::getInstance(), kStringCharMemoryLabel), 2, ++y, NULL);
		Printer::text(I18n::getText(I18n::getInstance(), kStringBgmapMemoryLabel), 28, 18, NULL);
	}
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
// CLASS' PRIVATE METHODS
//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::constructor()
{
	// Always explicitly call the base's constructor 
	Base::constructor();

	/*
	 * Check assets/stage/AnimationSchemesStageSpec.c
	 */
	extern StageROMSpec AnimationSchemesStageSpec;
	this->stageSpec = (StageSpec*)&AnimationSchemesStageSpec;
	this->animatedSprites = new VirtualList();
	this->animationScheme = kAnimationsNoneStart + 1;
	this->spriteRotation = (Rotation){0, 0, 0};
	this->validSuboptionKeys = K_LL | K_LR | K_RU | K_RD | K_RL | K_RR;
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::destructor()
{
	if(!isDeleted(this->animatedSprites))
	{
		delete this->animatedSprites;
		this->animatedSprites = NULL;
	}

	// Always explicitly call the base's destructor 
	Base::destructor();
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::createSprites()
{
	// Virtual methods can be changed in real time (the change affects all the class instances, but this is a singleton)
	AnimationSchemesState::restoreMethods();

	// Check these specifications in assets/Actor/Sprites/Punk/Converted/Punk*ActorSpec.c		
	extern SpriteSpec PunkNotSharedSprite1SpriteSpec;
	extern SpriteSpec PunkSharedSprite1SpriteSpec;
	extern SpriteSpec PunkMultiframeSprite1SpriteSpec;

	SpriteSpec* spriteSpec = &PunkNotSharedSprite1SpriteSpec;

	switch(this->animationScheme)
	{
		case kAnimationsNotSharedTexture:

			/* When Sprites use non shared Textures they all have to update their graphics when animated. Each will reserve its
			* own chunk of graphics memory and updating all of them will require more processing resources.	 
			*/
			spriteSpec = &PunkNotSharedSprite1SpriteSpec;
			AnimationSchemesState::mutateMethod(showCharMemory, AnimationSchemesState::showCharMemoryForNotSharedTextures);
			break;

		case kAnimationsSharedTexture:

			/* When Sprites share a Texture (and the underlying TileSet) animating one of them will animate the others because the
			* underlying graphics are shared by all of them. This saves on performance too because the graphics memory
			* is only updated once.
			*/
			spriteSpec = &PunkSharedSprite1SpriteSpec;
			AnimationSchemesState::mutateMethod(showCharMemory, AnimationSchemesState::showCharMemoryForSharedTextures);
			break;

		case kAnimationsMultiframeTexture:

			/* Multiframe Textures write all the frames of animation in graphics memory.
			* They should always be shared, otherwise processing power would be wasted by writing multiple times the same spreadsheet.
			* The animations of the Sprites that use these Textures are not constrained to be in sync.
			*/
			spriteSpec = &PunkMultiframeSprite1SpriteSpec;
			AnimationSchemesState::mutateMethod(showCharMemory, AnimationSchemesState::showCharMemoryForMultiframeTextures);
			break;
	}

	for(int16 i = 0; i < 3; i++)
	{
		// Don't create Sprites directly
		Sprite animatedSprite = Sprite::safeCast(ComponentManager::createComponent(NULL, (ComponentSpec*)spriteSpec));

		if(!isDeleted(animatedSprite))
		{
			// I will need to access the sprites later on
			VirtualList::pushBack(this->animatedSprites, animatedSprite);
			
			PixelVector spritePosition = {__SCREEN_WIDTH / 2 + __SCREEN_WIDTH / 4 + 48 * (i - 1), __SCREEN_HEIGHT / 2 - 24, 1, 2};
			Sprite::setPosition(animatedSprite, &spritePosition);
			
			Sprite::play(animatedSprite, "Move", NULL);

			// Try to get the sprite's animation out of sync from the others'
			Sprite::setActualFrame(animatedSprite, i * 12 / 3);
		}
	}
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::removeSprites()
{
	if(!isDeleted(this->animatedSprites))
	{
		for(VirtualNode node = VirtualList::begin(this->animatedSprites); NULL != node; node = VirtualNode::getNext(node))
		{
			Sprite animatedSprite = Sprite::safeCast(VirtualNode::getData(node));
			
			if(!isDeleted(animatedSprite))
			{
				// Don't destroy the sprite directly		
				ComponentManager::destroyComponent(NULL, Component::safeCast(animatedSprite));
			}
		}

		VirtualList::clear(this->animatedSprites);
	}

	/*
	 * Cleaning graphics memory explicitly should not be done in general, the engine takes care of that 
	 * when swapping states. We do it here because we are manually displaying the contents of BGMAP memory.
	 */ 
	BgmapTextureManager::clearBgmapSegment(BgmapTextureManager::getInstance(), 0);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

/*
 * Virtual methods can be changed at runtime to alter a class' behavior. Mutating the methods affects 
 * all the instances of the class. At runtime, we override AnimationSchemesState::showCharMemory, 
 * look for mutateMethod calls below.
 */
void AnimationSchemesState::showCharMemory()
{}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::showBgmapMemory()
{
	int32 topBorder = 20;
	int32 bottomBorder = 1;
	int32 leftBorder = kAnimationsMultiframeTexture != this->animationScheme ? 28 : 1;
	int32 rightBorder = 0;
	int32 mxDisplacement = 0;
	int32 myDisplacement = 0;

	uint32 numberOfHWORDS = __SCREEN_WIDTH_IN_TILES - leftBorder - rightBorder;
	uint32 xOffset = leftBorder;

	for(int32 row = 0; row < __SCREEN_HEIGHT_IN_TILES - topBorder - bottomBorder; row++)
	{
		/*
		 * Normally, we shouldn't touch graphic memory directly, and the usage
		 * of PRINTABLE_BGMAP_AREA is a hack. But this showcases that the engine
		 * doesn't restrict low level access if desired.
		 */
		Mem::copyHWORD
		(
			AnimationSchemesState::getPrintingAddress(this) + ((row + topBorder) << 6) + xOffset,
			AnimationSchemesState::getPrintingAddress(this) + PRINTABLE_BGMAP_AREA + ((row + myDisplacement) << 6) + mxDisplacement,
			numberOfHWORDS
		);
	}
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::showCharMemoryForNotSharedTextures()
{
	int32 topBorder = 21;
	int32 leftBorder = 1;

	const uint16 charMemoryMap[] =
	{
		0,	1,	2,	3,	4,	5,	6,	7,
		8,	9,	10,	11,	12,	13,	14,	15,
		16,	17,	18,	19,	20,	21,	22,	23,
		24,	25,	26,	27,	28,	29,	30,	31
	};

	int16 row = 0;
	uint32 xOffset = leftBorder;

	for(VirtualNode node = VirtualList::begin(this->animatedSprites); NULL != node; node = VirtualNode::getNext(node), row += 2)
	{
		Sprite animatedSprite = Sprite::safeCast(VirtualNode::getData(node));
		
		if(isDeleted(animatedSprite))
		{
			continue;
		}

		Texture texture = Sprite::getTexture(animatedSprite);

		if(isDeleted(texture))
		{
			continue;
		}

		TileSet tileSet = Texture::getTileSet(texture, false);

		if(isDeleted(tileSet))
		{
			continue;
		}

		Mem::addOffsetToHWORD
		(
			AnimationSchemesState::getPrintingAddress(this) + ((row + topBorder) << 6) + xOffset,
			(uint16*)charMemoryMap,
			TileSet::getNumberOfChars(tileSet),
			TileSet::getOffset(tileSet)
		);
	}
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::showCharMemoryForSharedTextures()
{
	int32 topBorder = 21;
	int32 leftBorder = 1;

	const uint16 charMemoryMap[] =
	{
		0,	1,	2,	3,	4,	5,	6,	7,
		8,	9,	10,	11,	12,	13,	14,	15,
		16,	17,	18,	19,	20,	21,	22,	23,
		24,	25,	26,	27,	28,	29,	30,	31
	};

	Sprite animatedSprite = Sprite::safeCast(VirtualList::front(this->animatedSprites));
	Texture texture = NULL;
	TileSet tileSet = NULL;
	
	if(isDeleted(animatedSprite))
	{
		return;
	}

	texture = Sprite::getTexture(animatedSprite);

	if(isDeleted(texture))
	{
		return;
	}

	tileSet = Texture::getTileSet(texture, false);

	if(isDeleted(tileSet))
	{
		return;
	}

	uint32 xOffset = leftBorder;

	Mem::addOffsetToHWORD
	(
		AnimationSchemesState::getPrintingAddress(this) + ((topBorder) << 6) + xOffset,
		(uint16*)charMemoryMap,
		TileSet::getNumberOfChars(tileSet),
		TileSet::getOffset(tileSet)
	);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

void AnimationSchemesState::showCharMemoryForMultiframeTextures()
{
	int32 topBorder = 11;
	int32 leftBorder = 1;

	const uint16 charMemoryMap[] =
	{
		0,	1,	2,	3,	4,	5,	6,	7,
		8,	9,	10,	11,	12,	13,	14,	15,
		16,	17,	18,	19,	20,	21,	22,	23,
		24,	25,	26,	27,	28,	29,	30,	31
	};

	Sprite animatedSprite = Sprite::safeCast(VirtualList::front(this->animatedSprites));
	Texture texture = NULL;
	TileSet tileSet = NULL;
	
	if(isDeleted(animatedSprite))
	{
		return;
	}

	texture = Sprite::getTexture(animatedSprite);

	if(isDeleted(texture))
	{
		return;
	}

	tileSet = Texture::getTileSet(texture, false);

	if(isDeleted(tileSet))
	{
		return;
	}

	int16 charsPerFrame = TileSet::getNumberOfChars(tileSet) / Texture::getNumberOfFrames(texture);
	int32 xOffset = leftBorder;
	int16 yOffset = topBorder;

	// Copy the map into BGMAP memory calculating the number of char for each reference
	for(uint16 frame = 0; frame <= Texture::getNumberOfFrames(texture); frame++, yOffset += 1)
	{
		if(18 <= yOffset)
		{
			break;
		}

		Mem::addOffsetToHWORD
		(
			AnimationSchemesState::getPrintingAddress(this) + ((yOffset) << 6) + xOffset,
			(uint16*)charMemoryMap,
			charsPerFrame,
			TileSet::getOffset(tileSet) + frame * charsPerFrame
		);
	}
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————

uint16* AnimationSchemesState::getPrintingAddress()
{
	return PrintingSprite::getPrintingAddress(Printer::getActiveSprite(), false);
}

//——————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————————
