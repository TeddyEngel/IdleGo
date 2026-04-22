#include <gtest/gtest.h>

#include "net/IHttpClient.hpp"

TEST(HttpResponseTests, DefaultConstruction_HasZeroStatusCode)
{
    // Arrange & Act
    HttpResponse response{};

    // Assert
    EXPECT_EQ(0, response.statusCode);
}

TEST(HttpResponseTests, DefaultConstruction_HasEmptyBody)
{
    // Arrange & Act
    HttpResponse response{};

    // Assert
    EXPECT_TRUE(response.body.empty());
}

TEST(HttpResponseTests, DefaultConstruction_SuccessIsFalse)
{
    // Arrange & Act
    HttpResponse response{};

    // Assert
    EXPECT_FALSE(response.success);
}

TEST(HttpResponseTests, DefaultConstruction_HasEmptyError)
{
    // Arrange & Act
    HttpResponse response{};

    // Assert
    EXPECT_TRUE(response.error.empty());
}

TEST(HttpResponseTests, SuccessfulResponse_HasStatusCode200)
{
    // Arrange & Act
    HttpResponse response{200, "{\"data\": \"test\"}", true, ""};

    // Assert
    EXPECT_EQ(200, response.statusCode);
    EXPECT_EQ("{\"data\": \"test\"}", response.body);
    EXPECT_TRUE(response.success);
    EXPECT_TRUE(response.error.empty());
}

TEST(HttpResponseTests, FailedResponse_HasErrorMessage)
{
    // Arrange & Act
    HttpResponse response{500, "", false, "Internal Server Error"};

    // Assert
    EXPECT_EQ(500, response.statusCode);
    EXPECT_TRUE(response.body.empty());
    EXPECT_FALSE(response.success);
    EXPECT_EQ("Internal Server Error", response.error);
}
