#include"../../include/components/Components.h"
#include"../../include/core/InputHandler.h"

InputComponent::InputComponent() {
	playerInputHandler = std::make_shared<PlayerInputHandler>();
}
