#include <gtest/gtest.h>

#include "Signal.hpp"

#include <algorithm>
#include <limits>
#include <vector>

class SignalTests : public ::testing::Test
{
};

TEST_F(SignalTests, Subscribe_WhenCalled_ReturnsNonNegativeHandle)
{
    // Arrange
    Signal<int> signal;

    // Act
    auto handle = signal.subscribe([](int) {});

    // Assert
    EXPECT_GE(handle, 0);
}

TEST_F(SignalTests, Emit_WithSubscriber_CallsSubscriberWithValue)
{
    // Arrange
    Signal<int> signal;
    int receivedValue = 0;
    signal.subscribe([&receivedValue](int value) {
        receivedValue = value;
    });

    // Act
    signal.emit(42);

    // Assert
    EXPECT_EQ(42, receivedValue);
}

TEST_F(SignalTests, Emit_WithMultipleSubscribers_CallsAllSubscribers)
{
    // Arrange
    Signal<int> signal;
    int count = 0;
    signal.subscribe([&count](int) { count++; });
    signal.subscribe([&count](int) { count++; });
    signal.subscribe([&count](int) { count++; });

    // Act
    signal.emit(0);

    // Assert
    EXPECT_EQ(3, count);
}

TEST_F(SignalTests, Unsubscribe_AfterEmit_StopsCallingCallback)
{
    // Arrange
    Signal<int> signal;
    int count = 0;
    auto handle = signal.subscribe([&count](int) { count++; });
    signal.emit(0);

    // Act
    signal.unsubscribe(handle);
    signal.emit(0);

    // Assert
    EXPECT_EQ(1, count);
}

TEST_F(SignalTests, Emit_WithMultipleArguments_PassesAllArguments)
{
    // Arrange
    Signal<int, float, std::string> signal;
    int receivedInt = 0;
    float receivedFloat = 0.0f;
    std::string receivedString;
    signal.subscribe([&](int i, float f, const std::string& s) {
        receivedInt = i;
        receivedFloat = f;
        receivedString = s;
    });

    // Act
    signal.emit(10, 3.14f, "hello");

    // Assert
    EXPECT_EQ(10, receivedInt);
    EXPECT_FLOAT_EQ(3.14f, receivedFloat);
    EXPECT_EQ("hello", receivedString);
}

TEST_F(SignalTests, Emit_WithNoArguments_CallsSubscriber)
{
    // Arrange
    Signal<> signal;
    bool called = false;
    signal.subscribe([&called]() {
        called = true;
    });

    // Act
    signal.emit();

    // Assert
    EXPECT_TRUE(called);
}

TEST_F(SignalTests, Unsubscribe_WithInvalidHandle_HasNoEffect)
{
    // Arrange
    Signal<int> signal;
    int count = 0;
    signal.subscribe([&count](int) { count++; });

    // Act
    signal.unsubscribe(999);
    signal.emit(0);

    // Assert
    EXPECT_EQ(1, count);
}

TEST_F(SignalTests, Emit_WithNoSubscribers_DoesNotThrow)
{
    // Arrange
    Signal<int> signal;

    // Act & Assert
    EXPECT_NO_THROW(signal.emit(42));
}

TEST_F(SignalTests, Subscribe_MultipleTimes_ReturnsUniqueHandles)
{
    // Arrange
    Signal<int> signal;

    // Act
    auto handle1 = signal.subscribe([](int) {});
    auto handle2 = signal.subscribe([](int) {});
    auto handle3 = signal.subscribe([](int) {});

    // Assert
    EXPECT_NE(handle1, handle2);
    EXPECT_NE(handle2, handle3);
    EXPECT_NE(handle1, handle3);
}

TEST_F(SignalTests, Emit_WhenSubscriberUnsubscribesDuringEmit_DoesNotCrash)
{
    // Arrange
    Signal<int> signal;
    Signal<int>::Handle handleToRemove = 0;
    int callCount = 0;

    handleToRemove = signal.subscribe([&](int) {
        callCount++;
        signal.unsubscribe(handleToRemove);
    });
    signal.subscribe([&](int) {
        callCount++;
    });

    // Act & Assert
    EXPECT_NO_THROW(signal.emit(42));
    EXPECT_EQ(2, callCount);
}

TEST_F(SignalTests, Emit_WhenSubscriberUnsubscribesOtherDuringEmit_RemovesFromFutureEmits)
{
    // Arrange
    Signal<int> signal;
    Signal<int>::Handle secondHandle = 0;
    int firstCallCount = 0;
    int secondCallCount = 0;

    signal.subscribe([&](int) {
        firstCallCount++;
        signal.unsubscribe(secondHandle);
    });
    secondHandle = signal.subscribe([&](int) {
        secondCallCount++;
    });

    // Act
    signal.emit(42);
    int secondCallCountAfterFirstEmit = secondCallCount;
    signal.emit(42);

    // Assert
    EXPECT_EQ(2, firstCallCount);
    EXPECT_EQ(secondCallCountAfterFirstEmit, secondCallCount);
}

TEST_F(SignalTests, Emit_WhenSubscriberAddsNewSubscriberDuringEmit_DoesNotCallNewSubscriber)
{
    // Arrange
    Signal<int> signal;
    int originalCallCount = 0;
    int newCallCount = 0;

    signal.subscribe([&](int) {
        originalCallCount++;
        signal.subscribe([&](int) {
            newCallCount++;
        });
    });

    // Act
    signal.emit(42);

    // Assert
    EXPECT_EQ(1, originalCallCount);
    EXPECT_EQ(0, newCallCount);
}

TEST_F(SignalTests, SubscriberCount_AfterSubscribeAndUnsubscribe_ReturnsCorrectCount)
{
    // Arrange
    Signal<int> signal;
    EXPECT_EQ(0u, signal.subscriberCount());

    // Act & Assert
    auto handle1 = signal.subscribe([](int) {});
    EXPECT_EQ(1u, signal.subscriberCount());

    auto handle2 = signal.subscribe([](int) {});
    EXPECT_EQ(2u, signal.subscriberCount());

    signal.unsubscribe(handle1);
    EXPECT_EQ(1u, signal.subscriberCount());

    signal.unsubscribe(handle2);
    EXPECT_EQ(0u, signal.subscriberCount());
}

TEST_F(SignalTests, Subscribe_ManyTimes_AllHandlesRemainUnique)
{
    // Arrange
    Signal<int> signal;

    // Act
    std::vector<Signal<int>::Handle> handles;
    for (int i = 0; i < 100; ++i)
        handles.push_back(signal.subscribe([](int) {}));

    // Assert
    std::sort(handles.begin(), handles.end());
    auto uniqueEnd = std::unique(handles.begin(), handles.end());
    EXPECT_EQ(handles.end(), uniqueEnd);
}

TEST_F(SignalTests, kInvalidHandle_IsMaxSizeT)
{
    // Assert
    EXPECT_EQ(std::numeric_limits<std::size_t>::max(), Signal<int>::kInvalidHandle);
}
