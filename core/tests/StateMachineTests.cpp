#include <gtest/gtest.h>

#include "StateMachine.hpp"

enum class TestState
{
    Idle,
    Running,
    Paused,
    Stopped
};

class StateMachineTests : public ::testing::Test
{
};

TEST_F(StateMachineTests, Constructor_WithInitialState_SetsCurrentState)
{
    // Arrange & Act
    StateMachine<TestState> machine(TestState::Idle);

    // Assert
    EXPECT_EQ(TestState::Idle, machine.getState());
}

TEST_F(StateMachineTests, GetPreviousState_WhenJustCreated_ReturnsInitialState)
{
    // Arrange & Act
    StateMachine<TestState> machine(TestState::Idle);

    // Assert
    EXPECT_EQ(TestState::Idle, machine.getPreviousState());
}

TEST_F(StateMachineTests, SetState_ToNewState_ChangesCurrentState)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);

    // Act
    machine.setState(TestState::Running);

    // Assert
    EXPECT_EQ(TestState::Running, machine.getState());
}

TEST_F(StateMachineTests, SetState_ToNewState_UpdatesPreviousState)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);

    // Act
    machine.setState(TestState::Running);

    // Assert
    EXPECT_EQ(TestState::Idle, machine.getPreviousState());
}

TEST_F(StateMachineTests, SetState_ToSameState_DoesNothing)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);
    bool enterCalled = false;
    machine.onEnter(TestState::Idle, [&enterCalled]() { enterCalled = true; });

    // Act
    machine.setState(TestState::Idle);

    // Assert
    EXPECT_FALSE(enterCalled);
    EXPECT_EQ(TestState::Idle, machine.getState());
}

TEST_F(StateMachineTests, IsInState_WhenInState_ReturnsTrue)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Running);

    // Act & Assert
    EXPECT_TRUE(machine.isInState(TestState::Running));
    EXPECT_FALSE(machine.isInState(TestState::Idle));
}

TEST_F(StateMachineTests, OnEnter_WhenStateEntered_CallsCallback)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);
    bool enterCalled = false;
    machine.onEnter(TestState::Running, [&enterCalled]() { enterCalled = true; });

    // Act
    machine.setState(TestState::Running);

    // Assert
    EXPECT_TRUE(enterCalled);
}

TEST_F(StateMachineTests, OnExit_WhenStateExited_CallsCallback)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);
    bool exitCalled = false;
    machine.onExit(TestState::Idle, [&exitCalled]() { exitCalled = true; });

    // Act
    machine.setState(TestState::Running);

    // Assert
    EXPECT_TRUE(exitCalled);
}

TEST_F(StateMachineTests, SetState_CallsExitBeforeEnter)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);
    int callOrder = 0;
    int exitOrder = 0;
    int enterOrder = 0;

    machine.onExit(TestState::Idle, [&]() { exitOrder = ++callOrder; });
    machine.onEnter(TestState::Running, [&]() { enterOrder = ++callOrder; });

    // Act
    machine.setState(TestState::Running);

    // Assert
    EXPECT_EQ(1, exitOrder);
    EXPECT_EQ(2, enterOrder);
}

TEST_F(StateMachineTests, Update_CallsCurrentStateUpdateCallback)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Running);
    float receivedDeltaTime = 0.0f;
    machine.onUpdate(TestState::Running, [&receivedDeltaTime](float dt) { receivedDeltaTime = dt; });

    // Act
    machine.update(0.016f);

    // Assert
    EXPECT_FLOAT_EQ(0.016f, receivedDeltaTime);
}

TEST_F(StateMachineTests, Update_WhenNoCallback_DoesNotCrash)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);

    // Act & Assert - should not crash
    machine.update(0.016f);
}

TEST_F(StateMachineTests, Update_OnlyCallsCurrentStateCallback)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);
    bool idleUpdated = false;
    bool runningUpdated = false;

    machine.onUpdate(TestState::Idle, [&idleUpdated](float) { idleUpdated = true; });
    machine.onUpdate(TestState::Running, [&runningUpdated](float) { runningUpdated = true; });

    // Act
    machine.update(0.016f);

    // Assert
    EXPECT_TRUE(idleUpdated);
    EXPECT_FALSE(runningUpdated);
}

TEST_F(StateMachineTests, MultipleTransitions_TracksStateCorrectly)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);

    // Act
    machine.setState(TestState::Running);
    machine.setState(TestState::Paused);
    machine.setState(TestState::Stopped);

    // Assert
    EXPECT_EQ(TestState::Stopped, machine.getState());
    EXPECT_EQ(TestState::Paused, machine.getPreviousState());
}

TEST_F(StateMachineTests, OnEnter_WithNoCallbackRegistered_DoesNotCrash)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);

    // Act & Assert - should not crash
    machine.setState(TestState::Running);
}

TEST_F(StateMachineTests, OnExit_WithNoCallbackRegistered_DoesNotCrash)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);

    // Act & Assert - should not crash
    machine.setState(TestState::Running);
}

TEST_F(StateMachineTests, Callbacks_CanModifyExternalState)
{
    // Arrange
    StateMachine<TestState> machine(TestState::Idle);
    int counter = 0;

    machine.onEnter(TestState::Running, [&counter]() { counter += 10; });
    machine.onUpdate(TestState::Running, [&counter](float) { counter += 1; });
    machine.onExit(TestState::Running, [&counter]() { counter += 100; });

    // Act
    machine.setState(TestState::Running);
    machine.update(0.0f);
    machine.update(0.0f);
    machine.setState(TestState::Paused);

    // Assert
    EXPECT_EQ(112, counter);
}
