
/**************************************************************************
 *                                                                        *
 *  Regina - A Normal Surface Theory Calculator                           *
 *  Test Suite                                                            *
 *                                                                        *
 *  Copyright (c) 1999-2026, Ben Burton                                   *
 *  For further details contact Ben Burton (bab@debian.org).              *
 *                                                                        *
 *  This program is free software: you can redistribute it and/or         *
 *  modify it under the terms of the GNU General Public License as        *
 *  published by the Free Software Foundation, either version 3 of the    *
 *  License, or (at your option) any later version.                       *
 *                                                                        *
 *  As an exception, when this program is distributed through (i) the     *
 *  App Store by Apple Inc.; (ii) the Mac App Store by Apple Inc.; or     *
 *  (iii) Google Play by Google Inc., then that store may impose any      *
 *  digital rights management, device limits and/or redistribution        *
 *  restrictions that are required by its terms of service.               *
 *                                                                        *
 *  This program is distributed in the hope that it will be useful, but   *
 *  WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU     *
 *  General Public License for more details.                              *
 *                                                                        *
 *  You should have received a copy of the GNU General Public License     *
 *  along with this program. If not, see <https://www.gnu.org/licenses/>. *
 *                                                                        *
 **************************************************************************/

#include <array>
#include <limits>
#include "concepts/core.h"
#include "maths/integer.h"
#include "maths/numbertheory.h"
#include "utilities/stringutils.h"

#include "testhelper.h"

using regina::ArbitraryPrecisionInteger;
using regina::CppInteger;
using regina::SignedCppInteger;
using regina::UnsignedCppInteger;

using regina::IntegerBase;
using regina::Integer;
using regina::LargeInteger;

// Some strings representing very large integers.
// We break these into smaller chunks because the long integer string constants
// break vim's syntax highlighting (for the entire file).
#define HUGE_INTEGER "1236498172" "6394781629" "3784619237" "8649187456" \
    "9283746672"
#define ENORMOUS_INTEGER "1157920892" "3731619542" "3570985008" "6879078532" \
    "6998466564" "0564039457" "5840079131" "29639936"

// A sequence of 256 zero digits.
#define ZEROES \
    "0000000000000000000000000000000000000000000000000000000000000000" \
    "0000000000000000000000000000000000000000000000000000000000000000" \
    "0000000000000000000000000000000000000000000000000000000000000000" \
    "0000000000000000000000000000000000000000000000000000000000000000"

template <ArbitraryPrecisionInteger IntegerType>
IntegerType gmpInteger(IntegerType x) {
    x.makeLarge();
    EXPECT_FALSE(x.isNative());
    return x;
}

template <UnsignedCppInteger Native>
struct NativeUnsignedLimits {
    using Signed = regina::MakeSigned<Native>;
    static_assert(regina::SignedCppInteger<Signed>);

    static constexpr Native min = std::numeric_limits<Native>::min();
    static constexpr Native max = std::numeric_limits<Native>::max();
    static constexpr Native maxSigned = std::numeric_limits<Signed>::max();
    static constexpr Native absMinSigned = maxSigned + 1;
    static constexpr Native rootBit = (Native(1) << (4 * sizeof(Native)));

    static constexpr std::array<Native, 12> nativeCases = { 0, 1, 2,
        (maxSigned / 2), (maxSigned / 2) + 1,
        maxSigned - 1, maxSigned, maxSigned + 1, maxSigned + 2,
        max - 2, max - 1, max };

    template <ArbitraryPrecisionInteger IntegerType>
    inline static const std::array<IntegerType, 43> reginaCases = {
        -IntegerType(max) - 1, -IntegerType(max),
        -IntegerType(absMinSigned) - 1, -IntegerType(absMinSigned),
            -IntegerType(maxSigned), -IntegerType(maxSigned) + 1,
        -IntegerType(absMinSigned / 2) - 1, -IntegerType(absMinSigned / 2),
        -Signed(rootBit) - 1, -Signed(rootBit), -Signed(rootBit) + 1,
        -Signed(rootBit / 2) - 1, -Signed(rootBit / 2),
            -Signed(rootBit / 2) + 1,
        -1, 0, 1,
        (rootBit / 2) - 1, rootBit / 2, (rootBit / 2) + 1,
        rootBit - 1, rootBit, rootBit + 1,
        (maxSigned / 2), (maxSigned / 2) + 1,
        maxSigned - 2, maxSigned - 1, maxSigned, maxSigned + 1,
        max - 1, max, IntegerType(max) + 1,
        -IntegerType(ULONG_MAX) - 1, -IntegerType(ULONG_MAX),
        IntegerType(LONG_MIN) - 1,
        LONG_MIN, LONG_MIN + 1, LONG_MAX - 1, LONG_MAX,
        (unsigned long)(LONG_MAX) + 1,
        ULONG_MAX - 1, ULONG_MAX, IntegerType(ULONG_MAX) + 1 };

    static void verify() {
        EXPECT_EQ(min, 0);
        EXPECT_EQ(maxSigned * 2 + 1, max);
        EXPECT_EQ(maxSigned + absMinSigned, max);
        EXPECT_LT(maxSigned, absMinSigned);
        EXPECT_LT(absMinSigned, max);
        EXPECT_EQ(rootBit * (rootBit >> 1), absMinSigned);
    }

    template <ArbitraryPrecisionInteger IntegerType>
    static IntegerType maxAs() {
        // We want (11...1) in binary.
        IntegerType ans;
        for (int i = 0; i < 8 * sizeof(Native); ++i) {
            ans *= 2;
            ++ans;
        }
        return ans;
    }
};

template <SignedCppInteger Native>
struct NativeSignedLimits {
    using Unsigned = regina::MakeUnsigned<Native>;
    static_assert(regina::UnsignedCppInteger<Unsigned>);

    static constexpr Native min = std::numeric_limits<Native>::min();
    static constexpr Native max = std::numeric_limits<Native>::max();

    static constexpr std::array<Native, 16> nativeCases = {
        min, min + 1, min + 2, min / 2 - 1, min / 2, min / 2 + 1,
        -2, -1, 0, 1, 2, max / 2, max / 2 + 1, max - 2, max - 1, max };

    // For reginaCases, use the corresponding NativeUnsignedLimits class.

    static void verify() {
        EXPECT_LT(min, 0);
        EXPECT_LT(0, max);
    }

    template <ArbitraryPrecisionInteger IntegerType>
    static IntegerType minAs() {
        // We want (-100...0) in binary.
        IntegerType ans = -1;
        for (int i = 1; i < 8 * sizeof(Native); ++i) {
            ans *= 2;
        }
        return ans;
    }

    template <ArbitraryPrecisionInteger IntegerType>
    static IntegerType maxAs() {
        // We want (+011...1) in binary.
        IntegerType ans;
        for (int i = 1; i < 8 * sizeof(Native); ++i) {
            ans *= 2;
            ++ans;
        }
        return ans;
    }
};

template <ArbitraryPrecisionInteger IntegerType>
static void verifyLarge(const IntegerType& x, const std::string& expect) {
    // Verifies that x uses a large integer representation, and appears
    // self-consistent with a string value equal to expect.
    SCOPED_TRACE_STDSTRING(expect);
    ASSERT_FALSE(expect.empty());

    int sign = (expect[0] == '-' ? -1 : expect[0] == '0' ? 0 : 1);

    EXPECT_FALSE(x.isNative());
    EXPECT_FALSE(x.isInfinite());
    EXPECT_EQ(x.stringValue(), expect);
    {
        std::ostringstream out;
        out << x;
        EXPECT_EQ(out.str(), expect);
    }
    EXPECT_EQ(x.sign(), sign);

    if (sign < 0) {
        EXPECT_LT(x, 0);
        EXPECT_FALSE(x.isZero());
    } else if (sign == 0) {
        EXPECT_EQ(x, 0);
        EXPECT_TRUE(x.isZero());
    } else {
        EXPECT_GT(x, 0);
        EXPECT_FALSE(x.isZero());
    }
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyNative(const IntegerType& x, long expect) {
    // Verifies that x uses a native integer representation, and appears
    // self-consistent with a long value equal to expect.
    SCOPED_TRACE_NUMERIC(expect);

    int sign = (expect < 0 ? -1 : expect == 0 ? 0 : 1);

    EXPECT_TRUE(x.isNative());
    EXPECT_FALSE(x.isInfinite());
    EXPECT_EQ(x.template unsafeValue<long>(), expect);
    EXPECT_NO_THROW({
        EXPECT_EQ(x.template safeValue<long>(), expect);
    });
    EXPECT_EQ(x.sign(), sign);

    std::string expectStr = std::to_string(expect);
    EXPECT_EQ(x.stringValue(), expectStr);
    {
        std::ostringstream out;
        out << x;
        EXPECT_EQ(out.str(), expectStr);
    }

    if (sign < 0) {
        EXPECT_LT(x, 0);
        EXPECT_FALSE(x.isZero());
    } else if (sign == 0) {
        EXPECT_EQ(x, 0);
        EXPECT_TRUE(x.isZero());
    } else {
        EXPECT_GT(x, 0);
        EXPECT_FALSE(x.isZero());
    }
}

static void verifyInfinite(const LargeInteger& x) {
    // Verifies that x appears to be self-consistent and equal to infinity.
    EXPECT_FALSE(x.isNative());
    EXPECT_TRUE(x.isInfinite());
    EXPECT_THROW({ x.template safeValue<long>(); }, regina::IntegerOverflow);
    EXPECT_EQ(x.sign(), 1);
    EXPECT_FALSE(x.isZero());
    EXPECT_EQ(x, LargeInteger::infinity);
    EXPECT_EQ(x.stringValue(), "inf");
    {
        std::ostringstream out;
        out << x;
        EXPECT_EQ(out.str(), "inf");
    }
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyIdentical(const IntegerType& x, const IntegerType& y) {
    // Verifies that x and y appear to be equal, _and_ with identical internal
    // representations.
    SCOPED_TRACE_REGINA(x);
    SCOPED_TRACE_REGINA(y);

    EXPECT_EQ(x, y);
    EXPECT_FALSE(x != y);
    EXPECT_EQ(x.isNative(), y.isNative());
    EXPECT_EQ(x.isInfinite(), y.isInfinite());
    if (x.isNative()) {
        EXPECT_EQ(x.template unsafeValue<long>(),
            y.template unsafeValue<long>());
    }
    EXPECT_EQ(x.str(), y.str());
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyCopyAssign(const IntegerType& x) {
    SCOPED_TRACE_REGINA(x);

    // Verify the copy constructor and self-assignment.
    {
        IntegerType y(x);
        verifyIdentical(y, x);

        y = y;
        verifyIdentical(y, x);
    }

    // Verify assignment to and from x.
    IntegerType z(5);
    verifyNative(z, 5);
    z = x;
    verifyIdentical(z, x);
    z = 7;
    verifyNative(z, 7);
    z = x;
    verifyIdentical(z, x);
    z = HUGE_INTEGER;
    verifyLarge(z, HUGE_INTEGER);
    z = x;
    verifyIdentical(z, x);
    z = "-" HUGE_INTEGER;
    verifyLarge(z, "-" HUGE_INTEGER);
    z = x;
    verifyIdentical(z, x);
    z = 8;
    verifyNative(z, 8);

    // Verify raw GMP assignment.
    z = x;
    verifyIdentical(z, x);
    IntegerType raw(HUGE_INTEGER);
    z.setRaw(raw.rawData());
    verifyLarge(z, HUGE_INTEGER);

    if (! x.isInfinite()) {
        // Note: calling rawData() will force a GMP representation.
        IntegerType large(x);
        large.makeLarge();

        IntegerType y(x);
        {
            IntegerType v(5);
            v.setRaw(y.rawData());
            verifyIdentical(v, large);
        }
        {
            IntegerType v(HUGE_INTEGER);
            v.setRaw(y.rawData());
            verifyIdentical(v, large);
        }

        // Ensure that y is not broken after using its raw data.
        verifyIdentical(y, large);
        EXPECT_EQ(large, x);
    }
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyCopyAssignLarge(const IntegerType& x,
        const std::string& expect) {
    verifyLarge(x, expect);
    verifyCopyAssign(x);
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyCopyAssignNative(const IntegerType& x, long expect) {
    verifyNative(x, expect);
    verifyCopyAssign(x);
}

static void verifyCopyAssignInfinite(const LargeInteger& x) {
    verifyInfinite(x);
    verifyCopyAssign(x);
}

template <ArbitraryPrecisionInteger IntegerType>
class IntegerTest : public testing::Test {
    protected:
        // A set of test cases that we can work through, in increasing order.
        // These are non-static, so that they are reconstructed for every test
        // (in case for some reason they change internal representation from
        // native to large during one or more tests).
        const std::array<IntegerType, 49> cases {
            // Too low for a native long:
            "-" ENORMOUS_INTEGER,
            "-" HUGE_INTEGER "2",
            "-" HUGE_INTEGER "1",
            "-" HUGE_INTEGER "0",
            "-" HUGE_INTEGER,
            -IntegerType(static_cast<unsigned long>(ULONG_MAX)),
            -IntegerType(static_cast<unsigned long>(LONG_MAX) + 3),
            -IntegerType(static_cast<unsigned long>(LONG_MAX) + 2),
            // Fits into a native long:
            LONG_MIN, -LONG_MAX, LONG_MIN+2, -32768, -32767,
            -5000, -4999, -4998, -4997, -3000, -1000,
            -5, -4, -3, -2, -1,
            0,
            1, 2, 3, 4, 5,
            1000, 3000, 4997, 4998, 4999, 5000,
            32767, 32768, LONG_MAX-2, LONG_MAX-1, LONG_MAX,
            // Too large for a native long:
            static_cast<unsigned long>(LONG_MAX) + 1,
            static_cast<unsigned long>(LONG_MAX) + 2,
            static_cast<unsigned long>(ULONG_MAX),
            HUGE_INTEGER,
            HUGE_INTEGER "0",
            HUGE_INTEGER "1",
            HUGE_INTEGER "2",
            ENORMOUS_INTEGER
        };

        // A set of test cases that fit inside a C++ long, in increasing order.
        inline static const std::array<long, 33> longCases {
            LONG_MIN, -LONG_MAX, LONG_MIN+2, -32768, -32767,
            -5000, -4999, -4998, -4997, -3000, -1000,
            -5, -4, -3, -2, -1,
            0,
            1, 2, 3, 4, 5,
            1000, 3000, 4997, 4998, 4999, 5000,
            32767, 32768, LONG_MAX-2, LONG_MAX-1, LONG_MAX
        };
};

using IntegerTypes = ::testing::Types<regina::Integer, regina::LargeInteger>;
TYPED_TEST_SUITE(IntegerTest, IntegerTypes);

TYPED_TEST(IntegerTest, cases) {
    // Verify that our test cases are native when we expect them to (so that
    // we know that the _other_ tests are testing what we intend).
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);
        EXPECT_EQ(x.isNative(), x >= LONG_MIN && x <= LONG_MAX);
    }
}

TYPED_TEST(IntegerTest, constructCopyAssignNative) {
    // Create some out-of-native-range integers using string manipulation.
    std::string sLongMaxInc = std::to_string(LONG_MAX);
    ++sLongMaxInc.back();
    std::string sLongMinDec = std::to_string(LONG_MIN);
    ++sLongMinDec.back();
    std::string sULongMax = std::to_string(ULONG_MAX);

    verifyCopyAssignNative(TypeParam(), 0);
    verifyCopyAssignNative(TypeParam(1), 1);
    verifyCopyAssignNative(TypeParam(2), 2);
    verifyCopyAssignNative(TypeParam(-1), -1);
    verifyCopyAssignNative(TypeParam(-2), -2);
    verifyCopyAssignNative(TypeParam(int(100)), 100);
    verifyCopyAssignNative(TypeParam(int(-32768)), -32768);
    verifyCopyAssignNative(TypeParam(unsigned(65535)), 65535);
    verifyCopyAssignNative(TypeParam(long(2147483647)), 2147483647);
    verifyCopyAssignNative(TypeParam(long(-2147483648)), -2147483648);
    verifyCopyAssignNative(TypeParam(long(LONG_MAX)), LONG_MAX);
    verifyCopyAssignNative(TypeParam(long(LONG_MIN)), LONG_MIN);
    verifyCopyAssignNative(TypeParam((unsigned long)(LONG_MAX)), LONG_MAX);
    verifyCopyAssignLarge(TypeParam(((unsigned long)(LONG_MAX)) + 1),
        sLongMaxInc);
    verifyCopyAssignLarge(-TypeParam(((unsigned long)(LONG_MAX)) + 2),
        sLongMinDec);
    verifyCopyAssignLarge(TypeParam((unsigned long)(ULONG_MAX)), sULongMax);

    TypeParam x;
    verifyCopyAssignNative(x, 0);
    x = 1;
    verifyCopyAssignNative(x, 1);
    x = 2;
    verifyCopyAssignNative(x, 2);
    x = -1;
    verifyCopyAssignNative(x, -1);
    x = -2;
    verifyCopyAssignNative(x, -2);
    x = int(100);
    verifyCopyAssignNative(x, 100);
    x = int(-32768);
    verifyCopyAssignNative(x, -32768);
    x = unsigned(65535);
    verifyCopyAssignNative(x, 65535);
    x = long(2147483647);
    verifyCopyAssignNative(x, 2147483647);
    x = long(-2147483648);
    verifyCopyAssignNative(x, -2147483648);
    x = long(LONG_MAX);
    verifyCopyAssignNative(x, LONG_MAX);
    x = long(LONG_MIN);
    verifyCopyAssignNative(x, LONG_MIN);
    x = (unsigned long)(LONG_MAX);
    verifyCopyAssignNative(x, LONG_MAX);
    x = ((unsigned long)(LONG_MAX)) + 1;
    verifyCopyAssignLarge(x, sLongMaxInc);
    x = ((unsigned long)(LONG_MAX)) + 2;
    x.negate();
    verifyCopyAssignLarge(x, sLongMinDec);
    x = (unsigned long)(ULONG_MAX);
    verifyCopyAssignLarge(x, sULongMax);
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyNativeFromString(const std::string& s, int base, long value) {
    std::string use[4] = { s, s + " \t\r\n  ", " \t\r\n  " + s,
        " \t\r\n  " + s + " \t\r\n  " };

    for (const std::string& str : use) {
        SCOPED_TRACE_STDSTRING(str);

        {
            IntegerType x(str, base);
            if (base > 0)
                EXPECT_EQ(x.stringValue(base), s);
            verifyCopyAssignNative(x, value);
        }
        {
            IntegerType x(str.c_str(), base);
            if (base > 0)
                EXPECT_EQ(x.stringValue(base), s);
            verifyCopyAssignNative(x, value);
        }

        if (base == 10) {
            {
                IntegerType x(5);
                EXPECT_TRUE(x.isNative());
                x = str;
                EXPECT_EQ(x.str(), s);
                verifyCopyAssignNative(x, value);
            }
            {
                IntegerType x(5);
                EXPECT_TRUE(x.isNative());
                x = str.c_str();
                EXPECT_EQ(x.str(), s);
                verifyCopyAssignNative(x, value);
            }
        }
    }

    // Try strings with errors.
    EXPECT_THROW({
        IntegerType(s + "!", base);
    }, regina::InvalidArgument);
    EXPECT_THROW({
        IntegerType((s + "!").c_str(), base);
    }, regina::InvalidArgument);
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyLargeFromString(const std::string& s) {
    std::string use[4] = { s, s + " \t\r\n  ", " \t\r\n  " + s,
        " \t\r\n  " + s + " \t\r\n  " };

    for (const std::string& str : use) {
        SCOPED_TRACE_STDSTRING(str);

        {
            IntegerType x(str, 10);
            verifyCopyAssignLarge(x, s);
        }
        {
            IntegerType x(str.c_str(), 10);
            verifyCopyAssignLarge(x, s);
        }
        {
            IntegerType x(5);
            EXPECT_TRUE(x.isNative());
            x = str;
            verifyCopyAssignLarge(x, s);
        }
        {
            IntegerType x(5);
            EXPECT_TRUE(x.isNative());
            x = str.c_str();
            verifyCopyAssignLarge(x, s);
        }
    }

    // Try strings with errors.
    EXPECT_THROW({ IntegerType(s + "!"); }, regina::InvalidArgument);
    EXPECT_THROW({ IntegerType((s + "!").c_str()); }, regina::InvalidArgument);
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyLargeFromString(const std::string& s, int base,
        const std::string& valueBase10) {
    std::string use[4] = { s, s + " \t\r\n  ", " \t\r\n  " + s,
        " \t\r\n  " + s + " \t\r\n  " };

    for (const std::string& str : use) {
        SCOPED_TRACE_STDSTRING(str);

        {
            IntegerType x(str, base);
            if (base > 0)
                EXPECT_EQ(x.stringValue(base), s);
            verifyCopyAssignLarge(x, valueBase10);
        }
        {
            IntegerType x(str.c_str(), base);
            if (base > 0)
                EXPECT_EQ(x.stringValue(base), s);
            verifyCopyAssignLarge(x, valueBase10);
        }
        if (base == 10) {
            {
                IntegerType x(5);
                EXPECT_TRUE(x.isNative());
                x = str;
                verifyCopyAssignLarge(x, s);
            }
            {
                IntegerType x(5);
                EXPECT_TRUE(x.isNative());
                x = str.c_str();
                verifyCopyAssignLarge(x, s);
            }
        }
    }

    // Try strings with errors.
    EXPECT_THROW({
        IntegerType(s + "!", base);
    }, regina::InvalidArgument);
    EXPECT_THROW({
        IntegerType((s + "!").c_str(), base);
    }, regina::InvalidArgument);
}

TYPED_TEST(IntegerTest, constructCopyAssignString) {
    // Create some out-of-native-range integers using string manipulation.
    std::string sLongMaxInc = std::to_string(LONG_MAX);
    ++sLongMaxInc.back();
    std::string sLongMinDec = std::to_string(LONG_MIN);
    ++sLongMinDec.back();
    std::string sULongMax = std::to_string(ULONG_MAX);

    verifyNativeFromString<TypeParam>(std::to_string(LONG_MAX), 10, LONG_MAX);
    verifyNativeFromString<TypeParam>(std::to_string(LONG_MIN), 10, LONG_MIN);
    verifyLargeFromString<TypeParam>(sLongMaxInc);
    verifyLargeFromString<TypeParam>(sLongMinDec);
    verifyLargeFromString<TypeParam>(sULongMax);
    verifyLargeFromString<TypeParam>(HUGE_INTEGER);
    verifyLargeFromString<TypeParam>("-" HUGE_INTEGER);

    // Test string constructors in different bases.
    verifyNativeFromString<TypeParam>("101", 2, 5);
    verifyNativeFromString<TypeParam>("-101", 2, -5);
    verifyNativeFromString<TypeParam>("121", 3, 16);
    verifyNativeFromString<TypeParam>("-121", 3, -16);
    verifyNativeFromString<TypeParam>("1af", 16, 431);
    verifyNativeFromString<TypeParam>("-1af", 16, -431);
    verifyNativeFromString<TypeParam>("201", 31, 1923);
    verifyNativeFromString<TypeParam>("-201", 31, -1923);
    verifyNativeFromString<TypeParam>("121", 0, 121);
    verifyNativeFromString<TypeParam>("-121", 0, -121);
    verifyNativeFromString<TypeParam>("034", 0, 28);
    verifyNativeFromString<TypeParam>("-034", 0, -28);
    verifyNativeFromString<TypeParam>("0x1af", 0, 431);
    verifyNativeFromString<TypeParam>("-0x1af", 0, -431);
    verifyNativeFromString<TypeParam>("0X1af", 0, 431);
    verifyNativeFromString<TypeParam>("-0X1af", 0, -431);
    // We split the strings below into chunks so that vim's syntax highlighting
    // can cope.
    verifyLargeFromString<TypeParam>("1" "000000000000000000000000000000", 29,
        "74462898441" "67512290229" "30182271994" "67668020601");
    verifyLargeFromString<TypeParam>("-1" "000000000000000000000000000000", 29,
        "-74462898441" "67512290229" "30182271994" "67668020601");
    verifyLargeFromString<TypeParam>(
        "74462898441" "67512290229" "30182271994" "67668020601",
        0, "74462898441" "67512290229" "30182271994" "67668020601");
    verifyLargeFromString<TypeParam>(
        "-74462898441" "67512290229" "30182271994" "67668020601",
        0, "-74462898441" "67512290229" "30182271994" "67668020601");
    verifyLargeFromString<TypeParam>(
        "01" "000000000000000000000000000000000000000000000",
        0, "4355614296" "5880123323" "3119497512" "66331066368");
    verifyLargeFromString<TypeParam>(
        "-01" "000000000000000000000000000000000000000000000",
        0, "-4355614296" "5880123323" "3119497512" "66331066368");
    verifyLargeFromString<TypeParam>("0x1" "0000000000000000000000000000000000",
        0, "8711228593" "1760246646" "6238995025" "32662132736");
    verifyLargeFromString<TypeParam>("-0x1" "0000000000000000000000000000000000",
        0, "-8711228593" "1760246646" "6238995025" "32662132736");
    verifyLargeFromString<TypeParam>("0X1" "0000000000000000000000000000000000",
        0, "8711228593" "1760246646" "6238995025" "32662132736");
    verifyLargeFromString<TypeParam>("-0X1" "0000000000000000000000000000000000",
        0, "-8711228593" "1760246646" "6238995025" "32662132736");
}

static void verifyInfiniteFromString(const char* str) {
    // Test construction and assignment from the given string, which should
    // be a recognised string representation of infinity.
    SCOPED_TRACE_CSTRING(str);
    std::string cppstr(str);

    {
        LargeInteger x(str);
        verifyInfinite(x);
    }
    {
        LargeInteger x(cppstr);
        verifyInfinite(x);
    }
    {
        LargeInteger x(5);
        EXPECT_TRUE(x.isNative());
        EXPECT_FALSE(x.isInfinite());
        x = str;
        verifyInfinite(x);
    }
    {
        LargeInteger x(5);
        EXPECT_TRUE(x.isNative());
        EXPECT_FALSE(x.isInfinite());
        x = cppstr;
        verifyInfinite(x);
    }
}

TYPED_TEST(IntegerTest, constructCopyAssignInfinity) {
    if constexpr (TypeParam::supportsInfinity) {
        verifyCopyAssignInfinite(TypeParam::infinity);

        // Ensure that makeInfinte() behaves correctly:
        {
            TypeParam x(5);
            EXPECT_TRUE(x.isNative());
            EXPECT_FALSE(x.isInfinite());
            x.makeInfinite();
            verifyCopyAssignInfinite(x);
        }
        {
            TypeParam x(HUGE_INTEGER);
            EXPECT_FALSE(x.isNative());
            EXPECT_FALSE(x.isInfinite());
            x.makeInfinite();
            verifyCopyAssignInfinite(x);
        }
        {
            TypeParam x(LargeInteger::infinity);
            verifyInfinite(x);
            x.makeInfinite();
            verifyCopyAssignInfinite(x);
        }

        // Test construction and assignment from strings:
        verifyInfiniteFromString("inf");
        verifyInfiniteFromString("infinity");
        verifyInfiniteFromString(" \tinf");
        verifyInfiniteFromString(" \tinfinity! ");
        verifyInfiniteFromString("  infimum");
    }
}

TYPED_TEST(IntegerTest, swap) {
    // Create LONG_MAX + 1 using direct string manipulation.
    std::string sLongMaxInc = std::to_string(LONG_MAX);
    ++sLongMaxInc.back();

    {
        TypeParam a(3);
        TypeParam b(LONG_MIN);
        TypeParam c(LONG_MAX); ++c;
        TypeParam d(HUGE_INTEGER);
        TypeParam e(1000);

        verifyNative(a, 3);
        verifyNative(b, LONG_MIN);
        verifyLarge(c, sLongMaxInc);
        verifyLarge(d, HUGE_INTEGER);
        verifyNative(e, 1000);

        std::swap(a, b); // native <-> native

        verifyNative(b, 3);
        verifyNative(a, LONG_MIN);

        std::swap(a, c); // native <-> long

        verifyLarge(a, sLongMaxInc);
        verifyNative(c, LONG_MIN);

        std::swap(a, d); // long <-> long

        verifyLarge(a, HUGE_INTEGER);
        verifyLarge(d, sLongMaxInc);

        std::swap(a, e); // long <-> native

        verifyNative(a, 1000);
        verifyLarge(e, HUGE_INTEGER);

        std::swap(a, a); // long <-> self

        verifyNative(a, 1000);

        std::swap(e, e); // large <-> self

        verifyLarge(e, HUGE_INTEGER);
    }

    if constexpr (TypeParam::supportsInfinity) {
        TypeParam a(3);
        TypeParam b(LONG_MIN);
        TypeParam c(LONG_MAX); ++c;
        TypeParam d(HUGE_INTEGER);
        TypeParam i(TypeParam::infinity);
        TypeParam j; j.makeInfinite();

        verifyNative(a, 3);
        verifyNative(b, LONG_MIN);
        verifyLarge(c, sLongMaxInc);
        verifyLarge(d, HUGE_INTEGER);
        verifyInfinite(i);
        verifyInfinite(j);

        std::swap(a, i); // native <-> infinity

        verifyInfinite(a);
        verifyNative(i, 3);

        std::swap(c, a); // long <-> infinity

        verifyLarge(a, sLongMaxInc);
        verifyInfinite(c);

        std::swap(c, d); // infinity <-> long

        verifyLarge(c, HUGE_INTEGER);
        verifyInfinite(d);

        std::swap(d, b); // infinity <-> native

        verifyInfinite(b);
        verifyNative(d, LONG_MIN);

        std::swap(b, j); // infinity <-> infinity

        verifyInfinite(b);
        verifyInfinite(j);

        std::swap(b, b); // infinity <-> self

        verifyInfinite(b);
    }
}

TYPED_TEST(IntegerTest, validAfterMove) {
    // We just need a few cases here, involving different kinds of
    // representations.
    std::vector moveCases { TypeParam(0), TypeParam(5),
        TypeParam(LONG_MIN), TypeParam(LONG_MAX),
        TypeParam("-" ENORMOUS_INTEGER), TypeParam(ENORMOUS_INTEGER) };
    if constexpr (TypeParam::supportsInfinity)
        moveCases.push_back(TypeParam::infinity);

    // Choose the integer to move from one place to another:
    for (const TypeParam& c : moveCases) {
        SCOPED_TRACE_REGINA(c);

        // Should the data being moved be forced to use GMP format?
        for (int forceLarge = 0; forceLarge < (c.isNative() ? 2 : 1);
                ++forceLarge) {
            SCOPED_TRACE_NUMERIC(forceLarge);

            // Choose an initial value for y (the integer that we move the
            // data into).  The point here is to ensure that, when moving
            // data from x into y, we don't end up with unwanted residue
            // originally from y living in an invalid manner within x.
            //
            // We describe this initial value using an iterator into moveCases.
            // This iterator can also be moveCases.end(), which indicates that
            // y should be default constructed (hence the awkward structure of
            // this loop).
            auto init = moveCases.begin();
            while (true) {
                // Choose the new value to assign to x after its original
                // value has been moved out:
                for (const TypeParam& d : moveCases) {
                    SCOPED_TRACE_REGINA(d);

                    TypeParam x(c);
                    if (forceLarge) {
                        x.makeLarge();
                        EXPECT_FALSE(x.isNative());
                    }
                    EXPECT_NO_THROW({ x.validate(); });
                    EXPECT_EQ(x, c);

                    TypeParam y;
                    if (init != moveCases.end()) {
                        y = *init;
                        EXPECT_EQ(y, *init);
                    } else {
                        EXPECT_EQ(y, 0);
                    }
                    EXPECT_NO_THROW({ y.validate(); });

                    y = std::move(x);
                    EXPECT_NO_THROW({ x.validate(); });
                    EXPECT_NO_THROW({ y.validate(); });
                    EXPECT_EQ(y, c);
                    if (forceLarge)
                        EXPECT_FALSE(y.isNative());

                    x = d;
                    EXPECT_NO_THROW({ x.validate(); });
                    EXPECT_EQ(x, d);
                }
                if (init == moveCases.end())
                    break;
                ++init;
            }
        }
    }
}

#ifdef INT128_AVAILABLE
static void verifyEqual128(const regina::NativeInteger<16>& x,
        const regina::NativeInteger<16>& y) {
    SCOPED_TRACE_REGINA(x);
    SCOPED_TRACE_REGINA(y);

    EXPECT_EQ(x, y);
    EXPECT_EQ(x.nativeValue(), y.nativeValue());
    EXPECT_EQ(x.str(), y.str());
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyNative128(const regina::NativeInteger<16>& native,
        const char* string) {
    EXPECT_EQ(native.str(), string);
    EXPECT_EQ(IntegerType(native).str(), string);
    {
        IntegerType assigned = 7;
        EXPECT_NE(assigned.str(), string);
        assigned = native;
        EXPECT_EQ(assigned.str(), string);
    }

    verifyEqual128(native,
        IntegerType(string).template safeValue<regina::Int128>());
    verifyEqual128(native,
        IntegerType(string).template unsafeValue<regina::Int128>());
    verifyEqual128(native,
        IntegerType(native).template safeValue<regina::Int128>());
    verifyEqual128(native,
        IntegerType(native).template unsafeValue<regina::Int128>());

    // Make sure large-to-native conversion works even for numbers that do not
    // enter the highest order long-sized block.  For most machines this means
    // the integers fit into a single long, so here we force them into a large
    // (GMP) representation regardless.
    IntegerType large(native);
    large.makeLarge();
    verifyEqual128(native, large.template safeValue<regina::Int128>());
    verifyEqual128(native, large.template unsafeValue<regina::Int128>());
}

TYPED_TEST(IntegerTest, constructNative128) {
    // Test conversions involving native types that are larger than long.
    regina::NativeInteger<16> pos62 = 1;
    pos62 *= 1073741824; // 2^30
    pos62 *= 1073741824; // 2^30
    pos62 *= 4;
    regina::NativeInteger<16> neg62 = -pos62;
    regina::NativeInteger<16> pos63 = pos62 * 2;
    regina::NativeInteger<16> neg63 = -pos63;
    regina::NativeInteger<16> pos64 = pos63 * 2;
    regina::NativeInteger<16> neg64 = -pos64;
    regina::NativeInteger<16> pos126 = pos63 * pos63;
    regina::NativeInteger<16> neg126 = -pos126;
    regina::NativeInteger<16> pos127 = pos126 * 2; // Should overflow to -2^127
    regina::NativeInteger<16> neg127 = neg126 * 2;

    regina::NativeInteger<16> pos126_62 = pos126 + pos62;
    regina::NativeInteger<16> pos126_63 = pos126 + pos63;
    regina::NativeInteger<16> neg126_62 = neg126 + neg62;
    regina::NativeInteger<16> neg126_63 = neg126 + neg63;

    regina::NativeInteger<16> maxVal =
        std::numeric_limits<regina::Int128>::max();
    EXPECT_EQ(maxVal, ~(regina::Int128(1) << 127));

    // We split the strings below into chunks so that vim's syntax highlighting
    // can cope.
    verifyNative128<TypeParam>(pos62, "4611686018" "427387904");
    verifyNative128<TypeParam>(neg62, "-4611686018" "427387904");
    verifyNative128<TypeParam>(pos63, "9223372036" "854775808");
    verifyNative128<TypeParam>(neg63, "-9223372036" "854775808");
    verifyNative128<TypeParam>(pos64, "1844674407" "3709551616");
    verifyNative128<TypeParam>(neg64, "-1844674407" "3709551616");
    verifyNative128<TypeParam>(pos126,
        "8507059173" "0234615865" "8436518579" "42052864");
    verifyNative128<TypeParam>(neg126,
        "-8507059173" "0234615865" "8436518579" "42052864");
    verifyNative128<TypeParam>(pos126_62,
        "8507059173" "0234615870" "4553378763" "69440768");
    verifyNative128<TypeParam>(neg126_62,
        "-8507059173" "0234615870" "4553378763" "69440768");
    verifyNative128<TypeParam>(pos126_63,
        "8507059173" "0234615875" "0670238947" "96828672");
    verifyNative128<TypeParam>(neg126_63,
        "-8507059173" "0234615875" "0670238947" "96828672");
    // Recall that pos127 overflows.
    verifyNative128<TypeParam>(pos127,
        "-1701411834" "6046923173" "1687303715" "884105728");
    verifyNative128<TypeParam>(neg127,
        "-1701411834" "6046923173" "1687303715" "884105728");
    verifyNative128<TypeParam>(maxVal,
        "1701411834" "6046923173" "1687303715" "884105727");
}
#endif

TYPED_TEST(IntegerTest, stringValue) {
    // We've already tested stringValue() heavily with the default base of 10.
    // Here we test other bases.

    EXPECT_EQ(TypeParam(0).stringValue(2), "0");
    EXPECT_EQ(TypeParam(0).stringValue(3), "0");
    EXPECT_EQ(TypeParam(0).stringValue(21), "0");
    EXPECT_EQ(TypeParam(0).stringValue(22), "0");
    EXPECT_EQ(TypeParam(0).stringValue(36), "0");
    EXPECT_EQ(TypeParam(42).stringValue(2), "101010");
    EXPECT_EQ(TypeParam(42).stringValue(3), "1120");
    EXPECT_EQ(TypeParam(42).stringValue(21), "20");
    EXPECT_EQ(TypeParam(42).stringValue(22), "1k");
    EXPECT_EQ(TypeParam(42).stringValue(36), "16");
    EXPECT_EQ(TypeParam(71).stringValue(36), "1z");
    EXPECT_EQ(TypeParam(-42).stringValue(2), "-101010");
    EXPECT_EQ(TypeParam(-42).stringValue(3), "-1120");
    EXPECT_EQ(TypeParam(-42).stringValue(21), "-20");
    EXPECT_EQ(TypeParam(-42).stringValue(22), "-1k");
    EXPECT_EQ(TypeParam(-42).stringValue(36), "-16");
    EXPECT_EQ(TypeParam(-71).stringValue(36), "-1z");

    // In the following tests, the hard-coded integer is 2^130.
    // As before, we split the strings into chunks so that vim's syntax
    // highlighting can cope.
    TypeParam pos( "13611294676" "83753853853" "49842972707" "2845824");
    TypeParam neg("-13611294676" "83753853853" "49842972707" "2845824");
    EXPECT_EQ(pos.stringValue(2), "1" "000000000000000000000000000000"
        "000000000000000000000000000000000000000000000000000000000000"
        "0000000000000000000000000000000000000000");
    EXPECT_EQ(pos.stringValue(4), "1" "000000000000000000000000000000"
        "00000000000000000000000000000000000");
    EXPECT_EQ(pos.stringValue(16), "4" "00000000000000000000000000000000");
    EXPECT_EQ(pos.stringValue(32), "1" "00000000000000000000000000");
    EXPECT_EQ(pos.stringValue(36), "1omfro7zwmumr3umxudzyj6scg");
    EXPECT_EQ(neg.stringValue(2), "-1" "000000000000000000000000000000"
        "000000000000000000000000000000000000000000000000000000000000"
        "0000000000000000000000000000000000000000");
    EXPECT_EQ(neg.stringValue(4), "-1" "000000000000000000000000000000"
        "00000000000000000000000000000000000");
    EXPECT_EQ(neg.stringValue(16), "-4" "00000000000000000000000000000000");
    EXPECT_EQ(neg.stringValue(32), "-1" "00000000000000000000000000");
    EXPECT_EQ(neg.stringValue(36), "-1omfro7zwmumr3umxudzyj6scg");

    if constexpr (TypeParam::supportsInfinity)
        for (int i = 2; i <= 36; ++i)
            EXPECT_EQ(TypeParam::infinity.stringValue(i), "inf");
}

template <regina::ArbitraryPrecisionInteger Int1,
    regina::ArbitraryPrecisionInteger Int2>
static void verifyEqual(const Int1& a, const Int2& b) {
    SCOPED_TRACE_REGINA(a);
    SCOPED_TRACE_REGINA(b);

    EXPECT_EQ(a, b);
    EXPECT_EQ(b, a);
    EXPECT_LE(a, b);
    EXPECT_LE(b, a);
    EXPECT_GE(a, b);
    EXPECT_GE(b, a);

    EXPECT_FALSE(a != b);
    EXPECT_FALSE(b != a);
    EXPECT_FALSE(a < b);
    EXPECT_FALSE(b < a);
    EXPECT_FALSE(a > b);
    EXPECT_FALSE(b > a);

    EXPECT_EQ(a.stringValue(), b.stringValue());
}

template <bool withInfinity>
static void verifyEqual(const IntegerBase<withInfinity>& a, long b) {
    SCOPED_TRACE_REGINA(a);
    SCOPED_TRACE_NUMERIC(b);

    EXPECT_EQ(a, b);
    EXPECT_LE(a, b);
    EXPECT_GE(a, b);

    EXPECT_FALSE(a != b);
    EXPECT_FALSE(a < b);
    EXPECT_FALSE(a > b);

    EXPECT_EQ(a.stringValue(), std::to_string(b));
    EXPECT_EQ(a.isZero(), b == 0);
}

template <regina::ArbitraryPrecisionInteger Int1,
    regina::ArbitraryPrecisionInteger Int2>
static void verifyLess(const Int1& a, const Int2& b) {
    SCOPED_TRACE_REGINA(a);
    SCOPED_TRACE_REGINA(b);

    EXPECT_NE(a, b);
    EXPECT_NE(b, a);
    EXPECT_LT(a, b);
    EXPECT_GT(b, a);
    EXPECT_LE(a, b);
    EXPECT_GE(b, a);

    EXPECT_FALSE(a == b);
    EXPECT_FALSE(b == a);
    EXPECT_FALSE(a > b);
    EXPECT_FALSE(a >= b);
    EXPECT_FALSE(b < a);
    EXPECT_FALSE(b <= a);
}

template <bool withInfinity>
static void verifyLess(const IntegerBase<withInfinity>& a, long b) {
    SCOPED_TRACE_REGINA(a);
    SCOPED_TRACE_NUMERIC(b);

    EXPECT_NE(a, b);
    EXPECT_LT(a, b);
    EXPECT_LE(a, b);

    EXPECT_FALSE(a == b);
    EXPECT_FALSE(a > b);
    EXPECT_FALSE(a >= b);
}

template <bool withInfinity>
static void verifyLess(long a, const IntegerBase<withInfinity>& b) {
    SCOPED_TRACE_NUMERIC(a);
    SCOPED_TRACE_REGINA(b);

    EXPECT_NE(b, a);
    EXPECT_GT(b, a);
    EXPECT_GE(b, a);

    EXPECT_FALSE(b == a);
    EXPECT_FALSE(b < a);
    EXPECT_FALSE(b <= a);
}

TYPED_TEST(IntegerTest, comparisons) {
    using Alt = IntegerBase<! TypeParam::supportsInfinity>;

    for (const auto& x : this->cases) {
        verifyEqual(x, x);

        TypeParam y(x);
        Alt yAlt(x);
        EXPECT_EQ(x.isNative(), y.isNative());
        EXPECT_EQ(x.isNative(), yAlt.isNative());
        verifyEqual(x, y);
        verifyEqual(x, yAlt);

        y.makeLarge();
        yAlt.makeLarge();
        EXPECT_FALSE(y.isNative());
        EXPECT_FALSE(yAlt.isNative());
        verifyEqual(x, y);
        verifyEqual(x, yAlt);
    }

    for (long x : this->longCases) {
        TypeParam a(x);
        TypeParam b(x);
        TypeParam c(x);
        c.makeLarge();

        EXPECT_TRUE(a.isNative());
        EXPECT_TRUE(b.isNative());
        EXPECT_FALSE(c.isNative());

        verifyEqual(a, a);
        verifyEqual(a, b);
        verifyEqual(a, c);
        verifyEqual(a, x);
        verifyEqual(c, x);

        EXPECT_TRUE(a.isNative());
        EXPECT_TRUE(b.isNative());
        EXPECT_FALSE(c.isNative());

        EXPECT_EQ(a.template unsafeValue<long>(), x);
        EXPECT_EQ(c.template unsafeValue<long>(), x);
        EXPECT_EQ(a.template safeValue<long>(), x);
        EXPECT_EQ(c.template safeValue<long>(), x);

        EXPECT_TRUE(a.isNative());
        EXPECT_FALSE(c.isNative());
    }

    for (size_t x = 0; x < this->cases.size(); ++x)
        for (size_t y = x + 1; y < this->cases.size(); ++y) {
            TypeParam a(this->cases[x]);
            TypeParam b(this->cases[y]);
            Alt aAlt(this->cases[x]);
            Alt bAlt(this->cases[y]);

            verifyLess(a, b);
            verifyLess(a, bAlt);
            verifyLess(aAlt, b);

            if (a.isNative()) {
                verifyLess(a.template unsafeValue<long>(), b);

                TypeParam p(a);
                p.makeLarge();
                EXPECT_FALSE(p.isNative());
                verifyLess(p, b);
            }
            if (b.isNative()) {
                verifyLess(a, b.template unsafeValue<long>());

                TypeParam q(b);
                q.makeLarge();
                EXPECT_FALSE(q.isNative());
                verifyLess(a, q);
            }
        }

    for (size_t x = 0; x < this->longCases.size(); ++x)
        for (size_t y = x + 1; y < this->longCases.size(); ++y) {
            TypeParam a(this->longCases[x]);
            TypeParam b(this->longCases[y]);

            TypeParam p(this->longCases[x]);
            TypeParam q(this->longCases[y]);
            p.makeLarge();
            q.makeLarge();

            EXPECT_TRUE(a.isNative());
            EXPECT_TRUE(b.isNative());
            EXPECT_FALSE(p.isNative());
            EXPECT_FALSE(q.isNative());

            verifyLess(a, b);
            verifyLess(a, q);
            verifyLess(p, b);
            verifyLess(p, q);
            verifyLess(a, this->longCases[y]);
            verifyLess(p, this->longCases[y]);
            verifyLess(this->longCases[x], b);
            verifyLess(this->longCases[x], q);
        }

    {
        LargeInteger inf(LargeInteger::infinity);

        EXPECT_EQ(inf, inf);
        if constexpr (TypeParam::supportsInfinity)
            EXPECT_EQ(inf, TypeParam(inf));

        for (const auto& x : this->cases)
            verifyLess(x, inf);

        for (long x : this->longCases) {
            TypeParam a(x);
            TypeParam b(x);
            b.makeLarge();

            EXPECT_TRUE(a.isNative());
            EXPECT_FALSE(b.isNative());

            verifyLess(a, inf);
            verifyLess(b, inf);

            EXPECT_TRUE(a.isNative());
            EXPECT_FALSE(b.isNative());
        }
    }
}

TYPED_TEST(IntegerTest, incDec) {
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);

        TypeParam up = x + 1;
        TypeParam down = x - 1;
        EXPECT_GT(up, x);
        EXPECT_LT(down, x);

        TypeParam i = x;

        EXPECT_EQ(i++, x);
        EXPECT_EQ(i, up);
        EXPECT_EQ(i--, up);
        EXPECT_EQ(i, x);

        EXPECT_EQ(--i, down);
        EXPECT_EQ(i, down);
        EXPECT_EQ(++i, x);
        EXPECT_EQ(i, x);
    }

    if constexpr (TypeParam::supportsInfinity) {
        {
            TypeParam i(TypeParam::infinity);
            verifyInfinite(++i);
            verifyInfinite(i);
        }
        {
            TypeParam i(TypeParam::infinity);
            verifyInfinite(i++);
            verifyInfinite(i);
        }
        {
            TypeParam i(TypeParam::infinity);
            verifyInfinite(--i);
            verifyInfinite(i);
        }
        {
            TypeParam i(TypeParam::infinity);
            verifyInfinite(i--);
            verifyInfinite(i);
        }
    }
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifySumNativeNative(long a, long b, const IntegerType& expect) {
    SCOPED_TRACE_NUMERIC(a);
    SCOPED_TRACE_NUMERIC(b);

    EXPECT_EQ(IntegerType(a) + b, expect);
    EXPECT_EQ(b + IntegerType(a), expect);
    EXPECT_EQ(a + IntegerType(b), expect);
    EXPECT_EQ(IntegerType(b) + a, expect);
    EXPECT_EQ(IntegerType(a) + IntegerType(b), expect);
    EXPECT_EQ(IntegerType(b) + IntegerType(a), expect);
    EXPECT_EQ(expect - a, b);
    EXPECT_EQ(expect - b, a);
    EXPECT_EQ(expect - IntegerType(a), b);
    EXPECT_EQ(expect - IntegerType(b), a);
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifySumLargeNative(const IntegerType& a, long b,
        const IntegerType& expect) {
    SCOPED_TRACE_REGINA(a);
    SCOPED_TRACE_NUMERIC(b);

    EXPECT_EQ(a + b, expect);
    EXPECT_EQ(b + a, expect);
    EXPECT_EQ(a + IntegerType(b), expect);
    EXPECT_EQ(IntegerType(b) + a, expect);
    EXPECT_EQ(expect - a, b);
    EXPECT_EQ(expect - b, a);
    EXPECT_EQ(expect - IntegerType(b), a);
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifySumLargeLarge(const IntegerType& a, const IntegerType& b,
        const IntegerType& expect) {
    SCOPED_TRACE_REGINA(a);
    SCOPED_TRACE_REGINA(b);

    EXPECT_EQ(a + b, expect);
    EXPECT_EQ(b + a, expect);
    EXPECT_EQ(expect - a, b);
    EXPECT_EQ(expect - b, a);
}

TYPED_TEST(IntegerTest, plusMinus) {
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);

        for (const auto& y : this->cases) {
            SCOPED_TRACE_REGINA(y);

            const TypeParam sum = x + y;
            const TypeParam diff = x - y;

            EXPECT_EQ(y + x, sum);
            EXPECT_EQ(-(y - x), diff);

            EXPECT_EQ(x + TypeParam(y), sum);
            EXPECT_EQ(TypeParam(x) + y, sum);
            EXPECT_EQ(TypeParam(x) + TypeParam(y), sum);
            EXPECT_EQ(x - TypeParam(y), diff);
            EXPECT_EQ(TypeParam(x) - y, diff);
            EXPECT_EQ(TypeParam(x) - TypeParam(y), diff);

            EXPECT_EQ((x + y) - y, x);
            EXPECT_EQ((x - y) + y, x);
            EXPECT_EQ((x + y) - x, y);
            EXPECT_EQ((x - y) - x, -y);
            EXPECT_EQ(((x + y) - x) - y, 0);
            EXPECT_EQ(((x + y) - y) - x, 0);
            EXPECT_EQ(((x - y) - x) + y, 0);
            EXPECT_EQ(((x - y) + y) - x, 0);

            {
                TypeParam z = x;
                EXPECT_EQ(z += y, sum);
                EXPECT_EQ(z, sum);
            }
            {
                TypeParam z = x;
                EXPECT_EQ(z += TypeParam(y), sum);
                EXPECT_EQ(z, sum);
            }
            {
                TypeParam z = x;
                EXPECT_EQ(z -= y, diff);
                EXPECT_EQ(z, diff);
            }
            {
                TypeParam z = x;
                EXPECT_EQ(z -= TypeParam(y), diff);
                EXPECT_EQ(z, diff);
            }

            if (y.sign() > 0) {
                EXPECT_GT(sum, x);
                EXPECT_LT(diff, x);
            } else if (y.sign() < 0) {
                EXPECT_LT(sum, x);
                EXPECT_GT(diff, x);
            } else {
                EXPECT_EQ(sum, x);
                EXPECT_EQ(diff, x);
            }

            if (x.sign() > 0) {
                EXPECT_GT(sum, y);
                EXPECT_GT(diff, -y);
            } else if (x.sign() < 0) {
                EXPECT_LT(sum, y);
                EXPECT_LT(diff, -y);
            } else {
                EXPECT_EQ(sum, y);
                EXPECT_EQ(diff, -y);
            }
        }

        for (long y : this->longCases) {
            SCOPED_TRACE_NUMERIC(y);

            const TypeParam sum = x + y;
            const TypeParam diff = x - y;

            EXPECT_EQ(y + x, sum);

            EXPECT_EQ(TypeParam(x) + y, sum);
            EXPECT_EQ(y + TypeParam(x), sum);
            EXPECT_EQ(TypeParam(x) - y, diff);

            EXPECT_EQ((x + y) - y, x);
            EXPECT_EQ((x - y) + y, x);
            EXPECT_EQ((x + y) - x, y);
            EXPECT_EQ(-((x - y) - x), y); // -y could overflow
            EXPECT_EQ(((x + y) - x) - y, 0);
            EXPECT_EQ(((x + y) - y) - x, 0);
            EXPECT_EQ(((x - y) - x) + y, 0);
            EXPECT_EQ(((x - y) + y) - x, 0);

            EXPECT_EQ((y + x) - y, x);
            EXPECT_EQ((y + x) - x, y);
            EXPECT_EQ(((y + x) - x) - y, 0);
            EXPECT_EQ(((y + x) - y) - x, 0);

            {
                TypeParam z = x;
                EXPECT_EQ(z += y, sum);
                EXPECT_EQ(z, sum);
            }
            {
                TypeParam z = x;
                EXPECT_EQ(z -= y, diff);
                EXPECT_EQ(z, diff);
            }

            if (y > 0) {
                EXPECT_GT(sum, x);
                EXPECT_LT(diff, x);
            } else if (y < 0) {
                EXPECT_LT(sum, x);
                EXPECT_GT(diff, x);
            } else {
                EXPECT_EQ(sum, x);
                EXPECT_EQ(diff, x);
            }

            if (x.sign() > 0) {
                EXPECT_GT(sum, y);
                EXPECT_LT(-diff, y); // -y could overflow
            } else if (x.sign() < 0) {
                EXPECT_LT(sum, y);
                EXPECT_GT(-diff, y); // -y could overflow
            } else {
                EXPECT_EQ(sum, y);
                EXPECT_EQ(-diff, y); // -y could overflow
            }
        }

        // Verify operating on one's self:
        {
            TypeParam z = x;
            z += z;
            EXPECT_EQ(z, x + x);
        }
        {
            TypeParam z = x;
            z -= z;
            EXPECT_EQ(z, 0);
        }

        // Other expected arithmetic properties:
        EXPECT_EQ(x + 0L, x);
        EXPECT_EQ(x - 0L, x);
        EXPECT_EQ(0L + x, x);
        EXPECT_EQ(x + TypeParam(), x);
        EXPECT_EQ(x - TypeParam(), x);
        EXPECT_EQ(TypeParam() + x, x);
        EXPECT_EQ(TypeParam() - x, -x);
    }

    // Ad-hoc tests for native {+,-} native:
    verifySumNativeNative<TypeParam>(3, 7, 10);
    verifySumNativeNative<TypeParam>(-3, 7, 4);
    verifySumNativeNative<TypeParam>(3, -7, -4);
    verifySumNativeNative<TypeParam>(-3, -7, -10);

    // Ad-hoc tests for large {+,-} native and native {+,-} large:
    verifySumLargeNative<TypeParam>(ENORMOUS_INTEGER "0", 3,
        ENORMOUS_INTEGER "3");
    verifySumLargeNative<TypeParam>("-" ENORMOUS_INTEGER "10", 3,
        "-" ENORMOUS_INTEGER "07");
    verifySumLargeNative<TypeParam>(ENORMOUS_INTEGER "10", -3,
        ENORMOUS_INTEGER "07");
    verifySumLargeNative<TypeParam>("-" ENORMOUS_INTEGER "0", -3,
        "-" ENORMOUS_INTEGER "3");

    verifySumLargeLarge<TypeParam>(ENORMOUS_INTEGER "10",
        "-" ENORMOUS_INTEGER "07", 3);
    verifySumLargeLarge<TypeParam>("-" ENORMOUS_INTEGER "10",
        ENORMOUS_INTEGER "07", -3);

    // Ad-hoc tests for large {+,-} large:
    verifySumLargeLarge<TypeParam>("3" ZEROES, "7" ZEROES, "10" ZEROES);
    verifySumLargeLarge<TypeParam>("3" ZEROES, "-7" ZEROES, "-4" ZEROES);
    verifySumLargeLarge<TypeParam>("-3" ZEROES, "7" ZEROES, "4" ZEROES);
    verifySumLargeLarge<TypeParam>("-3" ZEROES, "-7" ZEROES, "-10" ZEROES);

    // Test around overflow points:
    TypeParam longMaxInc(LONG_MAX); ++longMaxInc;
    TypeParam longMinDec(LONG_MIN); --longMinDec;

    verifySumNativeNative<TypeParam>(LONG_MAX, 1, longMaxInc);
    verifySumNativeNative<TypeParam>(LONG_MAX, 0, LONG_MAX);
    verifySumNativeNative<TypeParam>(LONG_MIN, -1, longMinDec);
    verifySumNativeNative<TypeParam>(LONG_MIN, 0, LONG_MIN);
    verifySumNativeNative<TypeParam>(LONG_MAX, LONG_MIN, -1);
    verifySumLargeNative<TypeParam>(longMaxInc, -1, LONG_MAX);
    verifySumLargeNative<TypeParam>(longMinDec, 1, LONG_MIN);
    verifySumLargeNative<TypeParam>(longMaxInc, LONG_MIN, 0);
    verifySumLargeNative<TypeParam>(longMaxInc, LONG_MAX, ULONG_MAX);
    verifySumLargeLarge<TypeParam>(longMaxInc, longMinDec, -1);
    EXPECT_EQ(TypeParam(LONG_MAX) + TypeParam(LONG_MAX) + 1,
        TypeParam(ULONG_MAX));

    for (int k : {4, 8, 16, 32, 64, 128, 256}) {
        // The following tests work in base 16.
        SCOPED_TRACE_NUMERIC(k);

        std::string z2k(k, '0');       // The string 00..0, of length k
        std::string z2k_1(k - 1, '0'); // The string 00..0, of length k-1
        std::string f2k(k, 'F');          // The string FF..F, of length k

        verifySumLargeNative(TypeParam(f2k, 16), 1,
            TypeParam("1" + z2k, 16));
        verifySumLargeNative(TypeParam("-" + f2k, 16), -1,
            TypeParam("-1" + z2k, 16));
        verifySumLargeNative(TypeParam("1" + z2k, 16), -1,
            TypeParam(f2k, 16));
        verifySumLargeNative(TypeParam("-1" + z2k, 16), 1,
            TypeParam("-" + f2k, 16));
        verifySumLargeLarge(TypeParam("-" + f2k, 16), TypeParam("1" + z2k, 16),
            TypeParam(1));
        verifySumLargeLarge(TypeParam(f2k, 16), TypeParam("-1" + z2k, 16),
            TypeParam(-1));

        verifySumLargeNative(TypeParam("1" + z2k_1 + "1", 16), -1,
            TypeParam("1" + z2k, 16));
        verifySumLargeNative(TypeParam("-1" + z2k_1 + "1", 16), 1,
            TypeParam("-1" + z2k, 16));
        verifySumLargeNative(TypeParam("1" + z2k, 16), 1,
            TypeParam("1" + z2k_1 + "1", 16));
        verifySumLargeNative(TypeParam("-1" + z2k, 16), -1,
            TypeParam("-1" + z2k_1 + "1", 16));
        verifySumLargeLarge(TypeParam("1" + z2k_1 + "1", 16),
            TypeParam("-1" + z2k, 16),
            TypeParam(1));
        verifySumLargeLarge(TypeParam("-1" + z2k_1 + "1", 16),
            TypeParam("1" + z2k, 16),
            TypeParam(-1));
    }

    if constexpr (TypeParam::supportsInfinity) {
        const TypeParam inf(TypeParam::infinity);

        verifyInfinite(inf + inf);
        verifyInfinite(inf + TypeParam(inf));
        verifyInfinite(TypeParam(inf) + inf);
        verifyInfinite(TypeParam(inf) + TypeParam(inf));
        verifyInfinite(inf - inf);
        verifyInfinite(inf - TypeParam(inf));
        verifyInfinite(TypeParam(inf) - inf);
        verifyInfinite(TypeParam(inf) - TypeParam(inf));

        {
            TypeParam tmp = TypeParam::infinity;
            tmp += tmp;
            verifyInfinite(tmp);
            tmp += inf;
            verifyInfinite(tmp);
            verifyInfinite(tmp += TypeParam(inf));
            verifyInfinite(tmp);
        }
        {
            TypeParam tmp = TypeParam::infinity;
            tmp -= tmp;
            verifyInfinite(tmp);
            tmp -= inf;
            verifyInfinite(tmp);
            verifyInfinite(tmp -= TypeParam(inf));
            verifyInfinite(tmp);
        }

        for (const auto& x : this->cases) {
            SCOPED_TRACE_REGINA(x);

            verifyInfinite(inf + x);
            verifyInfinite(inf + TypeParam(x));
            verifyInfinite(TypeParam(inf) + x);
            verifyInfinite(TypeParam(inf) + TypeParam(x));
            verifyInfinite(inf - x);
            verifyInfinite(inf - TypeParam(x));
            verifyInfinite(TypeParam(inf) - x);
            verifyInfinite(TypeParam(inf) - TypeParam(x));
            verifyInfinite(x + inf);
            verifyInfinite(x + TypeParam(inf));
            verifyInfinite(TypeParam(x) + inf);
            verifyInfinite(TypeParam(x) + TypeParam(inf));
            verifyInfinite(x - inf);
            verifyInfinite(x - TypeParam(inf));
            verifyInfinite(TypeParam(x) - inf);
            verifyInfinite(TypeParam(x) - TypeParam(inf));

            {
                TypeParam tmp = x;
                verifyInfinite(tmp += inf);
                verifyInfinite(tmp);
            }
            {
                TypeParam tmp = x;
                verifyInfinite(tmp += TypeParam(inf));
                verifyInfinite(tmp);
            }
            {
                TypeParam tmp = x;
                verifyInfinite(tmp -= inf);
                verifyInfinite(tmp);
            }
            {
                TypeParam tmp = x;
                verifyInfinite(tmp -= TypeParam(inf));
                verifyInfinite(tmp);
            }
            {
                TypeParam tmp = inf;
                verifyInfinite(tmp += x);
                verifyInfinite(tmp);
                verifyInfinite(tmp += TypeParam(x));
                verifyInfinite(tmp);
                verifyInfinite(tmp -= x);
                verifyInfinite(tmp);
                verifyInfinite(tmp -= TypeParam(x));
                verifyInfinite(tmp);
            }
        }

        for (long x : this->longCases) {
            SCOPED_TRACE_NUMERIC(x);

            verifyInfinite(inf + x);
            verifyInfinite(TypeParam(inf) + x);
            verifyInfinite(inf - x);
            verifyInfinite(TypeParam(inf) - x);
            verifyInfinite(x + inf);
            verifyInfinite(x + TypeParam(inf));

            {
                TypeParam tmp = inf;
                verifyInfinite(tmp += x);
                verifyInfinite(tmp);
                verifyInfinite(tmp -= x);
                verifyInfinite(tmp);
            }
        }
    }
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyProductNativeNative(long a, long b,
        const IntegerType& expect) {
    SCOPED_TRACE_NUMERIC(a);
    SCOPED_TRACE_NUMERIC(b);

    EXPECT_EQ(IntegerType(a) * b, expect);
    EXPECT_EQ(b * IntegerType(a), expect);
    EXPECT_EQ(a * IntegerType(b), expect);
    EXPECT_EQ(IntegerType(b) * a, expect);
    EXPECT_EQ(IntegerType(a) * IntegerType(b), expect);
    EXPECT_EQ(IntegerType(b) * IntegerType(a), expect);
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyProductLargeNative(const IntegerType& a, long b,
        const IntegerType& expect) {
    SCOPED_TRACE_REGINA(a);
    SCOPED_TRACE_NUMERIC(b);

    EXPECT_EQ(a * b, expect);
    EXPECT_EQ(b * a, expect);
    EXPECT_EQ(a * IntegerType(b), expect);
    EXPECT_EQ(IntegerType(b) * a, expect);
}

TYPED_TEST(IntegerTest, multiply) {
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);

        for (const auto& y : this->cases) {
            SCOPED_TRACE_REGINA(y);

            const TypeParam product = x * y;

            // Test the commutative law.
            EXPECT_EQ(y * x, product);

            // Test operations on rvalue references.
            EXPECT_EQ(x * TypeParam(y), product);
            EXPECT_EQ(TypeParam(x) * y, product);
            EXPECT_EQ(TypeParam(x) * TypeParam(y), product);

            // Test the distributive law.
            EXPECT_EQ(x * (y + 1), (x * y) + x);
            EXPECT_EQ(x * (y - 1), (x * y) - x);
            EXPECT_EQ(x * (y + TypeParam(HUGE_INTEGER)),
                (x * y) + (x * TypeParam(HUGE_INTEGER)));
            EXPECT_EQ(x * (y - TypeParam(HUGE_INTEGER)),
                (x * y) - (x * TypeParam(HUGE_INTEGER)));

            // Other simple arithmetic tests.
            EXPECT_EQ(x * (-y), -(x * y));
            EXPECT_EQ((-x) * (-y), x * y);
            EXPECT_EQ(x * (-y) + x * y, 0);

            // Test that *= behaves as it should.
            {
                TypeParam z = x;
                EXPECT_EQ(z *= y, product);
                EXPECT_EQ(z, product);
            }

            // Test signs and ordering.
            if (x.sign() > 0 && y.sign() > 0) {
                EXPECT_GT(product, 0);
                EXPECT_GE(product, x);
                EXPECT_GE(product, y);
            } else if (x.sign() > 0 && y.sign() < 0) {
                EXPECT_LT(product, 0);
                EXPECT_LE(product, -x);
                EXPECT_LE(product, y);
            } else if (x.sign() < 0 && y.sign() > 0) {
                EXPECT_LT(product, 0);
                EXPECT_LE(product, x);
                EXPECT_LE(product, -y);
            } else if (x.sign() < 0 && y.sign() < 0) {
                EXPECT_GT(product, 0);
                EXPECT_GE(product, -x);
                EXPECT_GE(product, -y);
            } else {
                EXPECT_EQ(product, 0);
            }
        }

        for (long y : this->longCases) {
            SCOPED_TRACE_NUMERIC(y);

            const TypeParam product = x * y;

            // Test the commutative law.
            EXPECT_EQ(y * x, product);

            // Test operations on rvalue references.
            EXPECT_EQ(TypeParam(x) * y, product);
            EXPECT_EQ(y * TypeParam(x), product);

            // Test the distributive law.
            EXPECT_EQ(x * (TypeParam(y) + 1), (x * y) + x);
            EXPECT_EQ(x * (TypeParam(y) - 1), (x * y) - x);
            EXPECT_EQ(x * (y + TypeParam(HUGE_INTEGER)),
                (x * y) + (x * TypeParam(HUGE_INTEGER)));
            EXPECT_EQ(x * (y + TypeParam("-" HUGE_INTEGER)),
                (x * y) - (x * TypeParam(HUGE_INTEGER)));

            // Other simple arithmetic tests.
            if (y != LONG_MIN) {
                // For y == LONG_MIN, this test requires large integer
                // representation which means we are already testing it above
                // when we loop through this->cases.
                EXPECT_EQ(x * (-y), -(x * y));
                EXPECT_EQ((-x) * (-y), x * y);
                EXPECT_EQ(x * (-y) + x * y, 0);
            }

            // Test that *= behaves as it should.
            {
                TypeParam z = x;
                EXPECT_EQ(z *= y, product);
                EXPECT_EQ(z, product);
            }

            // Test signs and ordering.
            if (x.sign() > 0 && y > 0) {
                EXPECT_GT(product, 0);
                EXPECT_GE(product, x);
                EXPECT_GE(product, y);
            } else if (x.sign() > 0 && y < 0) {
                EXPECT_LT(product, 0);
                EXPECT_LE(product, -x);
                EXPECT_LE(product, y);
            } else if (x.sign() < 0 && y > 0) {
                EXPECT_LT(product, 0);
                EXPECT_LE(product, x);
                EXPECT_LE(product, -y);
            } else if (x.sign() < 0 && y < 0) {
                EXPECT_GT(product, 0);
                EXPECT_GE(product, -x);
                EXPECT_GT(product, -(y + 1)); // Note: -y could overflow.
            } else {
                EXPECT_EQ(product, 0);
            }
        }

        // Verify operating on one's self:
        {
            TypeParam z = x;
            z *= z;
            EXPECT_EQ(z, x * x);
        }

        // Other expected arithmetic properties:
        verifyProductLargeNative(x, 2, x + x);
        verifyProductLargeNative(x, 1, x);
        verifyProductLargeNative(x, 0, TypeParam());
        verifyProductLargeNative(x, -1, -x);
        verifyProductLargeNative(x, -2, -x - x);
    }

    // Ad-hoc tests for native * native:
    verifyProductNativeNative<TypeParam>(3, 7, 21);
    verifyProductNativeNative<TypeParam>(3, -7, -21);
    verifyProductNativeNative<TypeParam>(-3, 7, -21);
    verifyProductNativeNative<TypeParam>(-3, -7, 21);

    // Ad-hoc tests for large * native and native * large:
    verifyProductLargeNative<TypeParam>(ENORMOUS_INTEGER, 100,
        ENORMOUS_INTEGER "00");
    verifyProductLargeNative<TypeParam>(ENORMOUS_INTEGER, -100,
        "-" ENORMOUS_INTEGER "00");
    verifyProductLargeNative<TypeParam>("-" ENORMOUS_INTEGER, -100,
        ENORMOUS_INTEGER "00");
    verifyProductLargeNative<TypeParam>("-" ENORMOUS_INTEGER, 100,
        "-" ENORMOUS_INTEGER "00");

    // Ad-hoc tests for large * large:
    EXPECT_EQ(TypeParam("3" ZEROES) * TypeParam("7" ZEROES),
        TypeParam("21" ZEROES ZEROES));
    EXPECT_EQ(TypeParam("3" ZEROES) * TypeParam("-7" ZEROES),
        TypeParam("-21" ZEROES ZEROES));
    EXPECT_EQ(TypeParam("-3" ZEROES) * TypeParam("7" ZEROES),
        TypeParam("-21" ZEROES ZEROES));
    EXPECT_EQ(TypeParam("-3" ZEROES) * TypeParam("-7" ZEROES),
        TypeParam("21" ZEROES ZEROES));

    // Test around overflow points:
    for (int k : {4, 8, 16, 32, 64, 128, 256}) {
        // The following tests work in base 16.
        SCOPED_TRACE_NUMERIC(k);

        std::string z2k(k, '0');       // The string 00..0, of length k
        std::string z2k_1(k - 1, '0'); // The string 00..0, of length k-1

        verifyProductLargeNative(TypeParam("-1" + z2k, 16), -1,
            TypeParam("1" + z2k, 16));
        verifyProductLargeNative(TypeParam("1" + z2k, 16), -1,
            TypeParam("-1" + z2k, 16));
        verifyProductLargeNative(TypeParam("-8" + z2k_1, 16), -2,
            TypeParam("1" + z2k, 16));
        verifyProductLargeNative(TypeParam("-4" + z2k_1, 16), 4,
            TypeParam("-1" + z2k, 16));
        verifyProductLargeNative(TypeParam("2" + z2k_1, 16), -8,
            TypeParam("-1" + z2k, 16));
        verifyProductLargeNative(TypeParam("1" + z2k_1, 16), 16,
            TypeParam("1" + z2k, 16));

        EXPECT_EQ(TypeParam("1" + z2k, 16) * TypeParam("1" + z2k, 16),
            TypeParam("1" + z2k + z2k, 16));
        EXPECT_EQ(TypeParam("-1" + z2k, 16) * TypeParam("1" + z2k, 16),
            TypeParam("-1" + z2k + z2k, 16));
        EXPECT_EQ(TypeParam("1" + z2k, 16) * TypeParam("-1" + z2k, 16),
            TypeParam("-1" + z2k + z2k, 16));
        EXPECT_EQ(TypeParam("-1" + z2k, 16) * TypeParam("-1" + z2k, 16),
            TypeParam("1" + z2k + z2k, 16));
    }

    TypeParam longMaxInc(LONG_MAX); ++longMaxInc;
    TypeParam longMinDec(LONG_MIN); --longMinDec;

    verifyProductNativeNative<TypeParam>(LONG_MIN, -1, longMaxInc);
    verifyProductLargeNative(longMaxInc, -1, TypeParam(LONG_MIN));

    verifyProductNativeNative<TypeParam>((LONG_MAX-1)/3, 3, LONG_MAX-1);
    verifyProductNativeNative<TypeParam>((LONG_MAX-1)/3, -3, LONG_MIN+2);
    verifyProductNativeNative<TypeParam>(-(LONG_MAX-1)/3, 3, LONG_MIN+2);
    verifyProductNativeNative<TypeParam>(-(LONG_MAX-1)/3, -3, LONG_MAX-1);

    verifyProductNativeNative<TypeParam>((LONG_MAX-1)/3 + 1, 3,
        (unsigned long)(LONG_MAX) + 2);
    verifyProductNativeNative<TypeParam>((LONG_MAX-1)/3 + 1, -3, longMinDec);
    verifyProductNativeNative<TypeParam>(-(LONG_MAX-1)/3 - 1, 3, longMinDec);
    verifyProductNativeNative<TypeParam>(-(LONG_MAX-1)/3 - 1, -3,
        (unsigned long)(LONG_MAX) + 2);

    if constexpr (TypeParam::supportsInfinity) {
        const TypeParam inf(TypeParam::infinity);

        verifyInfinite(inf * inf);
        verifyInfinite(inf * TypeParam(inf));
        verifyInfinite(TypeParam(inf) * inf);
        verifyInfinite(TypeParam(inf) * TypeParam(inf));

        {
            TypeParam tmp = TypeParam::infinity;
            tmp *= tmp;
            verifyInfinite(tmp);
            tmp *= inf;
            verifyInfinite(tmp);
            verifyInfinite(tmp *= TypeParam(inf));
            verifyInfinite(tmp);
        }

        for (const auto& x : this->cases) {
            SCOPED_TRACE_REGINA(x);

            verifyInfinite(inf * x);
            verifyInfinite(inf * TypeParam(x));
            verifyInfinite(TypeParam(inf) * x);
            verifyInfinite(TypeParam(inf) * TypeParam(x));
            verifyInfinite(x * inf);
            verifyInfinite(x * TypeParam(inf));
            verifyInfinite(TypeParam(x) * inf);
            verifyInfinite(TypeParam(x) * TypeParam(inf));

            {
                TypeParam tmp = x;
                verifyInfinite(tmp *= inf);
                verifyInfinite(tmp);
            }
            {
                TypeParam tmp = x;
                verifyInfinite(tmp *= TypeParam(inf));
                verifyInfinite(tmp);
            }
            {
                TypeParam tmp = inf;
                verifyInfinite(tmp *= x);
                verifyInfinite(tmp);
                verifyInfinite(tmp *= TypeParam(x));
                verifyInfinite(tmp);
            }
        }

        for (long x : this->longCases) {
            SCOPED_TRACE_NUMERIC(x);

            verifyInfinite(inf * x);
            verifyInfinite(TypeParam(inf) * x);
            verifyInfinite(x * inf);
            verifyInfinite(x * TypeParam(inf));

            {
                TypeParam tmp = inf;
                verifyInfinite(tmp *= x);
                verifyInfinite(tmp);
            }
        }
    }
}

TYPED_TEST(IntegerTest, divide) {
    // Rounding should always be towards zero.

    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);

        for (const auto& y : this->cases) {
            SCOPED_TRACE_REGINA(y);

            if (y == 0) {
                if constexpr (TypeParam::supportsInfinity) {
                    EXPECT_NO_THROW({
                        verifyInfinite(x / y);
                        verifyInfinite(x / TypeParam(y));
                        verifyInfinite(TypeParam(x) / y);
                        verifyInfinite(TypeParam(x) / TypeParam(y));
                        {
                            TypeParam tmp = x;
                            verifyInfinite(tmp /= y);
                        }
                        {
                            TypeParam tmp = x;
                            verifyInfinite(tmp /= TypeParam(y));
                        }
                    });
                } else {
                    EXPECT_THROW({ x / y; }, regina::DivisionByZero);
                    EXPECT_THROW({ x / TypeParam(y); }, regina::DivisionByZero);
                    EXPECT_THROW({ TypeParam(x) / y; }, regina::DivisionByZero);
                    EXPECT_THROW({ TypeParam(x) / TypeParam(y); },
                        regina::DivisionByZero);
                    {
                        TypeParam tmp = x;
                        EXPECT_THROW({ tmp /= y; }, regina::DivisionByZero);
                    }
                    {
                        TypeParam tmp = x;
                        EXPECT_THROW({ tmp /= TypeParam(y); },
                            regina::DivisionByZero);
                    }
                }
                continue;
            }

            // From here, y is non-zero.
            const TypeParam ans = x / y;

            if (ans == 0) {
                EXPECT_LT(x.abs(), y.abs());
            } else {
                // Check that we got the correct result, by multiplying again
                // and ensuring that the difference is in the correct range.
                TypeParam recover = ans * y;
                EXPECT_NE(recover, 0);
                if (recover > 0) {
                    EXPECT_LE(recover, x);
                    EXPECT_LT(x, recover + y.abs());
                } else {
                    EXPECT_LT(recover - y.abs(), x);
                    EXPECT_LE(x, recover);
                }
            }

            EXPECT_EQ(x / TypeParam(y), ans);
            EXPECT_EQ(TypeParam(x) / y, ans);
            EXPECT_EQ(TypeParam(x) / TypeParam(y), ans);
            {
                TypeParam tmp = x;
                EXPECT_EQ(tmp /= y, ans);
            }
            {
                TypeParam tmp = x;
                EXPECT_EQ(tmp /= TypeParam(y), ans);
            }

            EXPECT_EQ((x * y) / y, x);
            EXPECT_EQ(x / (-y), -ans);
            EXPECT_EQ((-x) / y, -ans);
            EXPECT_EQ((-x) / (-y), ans);

            // Manufacture some cases where we can test divExact / divByExact.
            // We will test this more thoroughly in the divisionAlg tests.
            const auto product = x * y;
            EXPECT_EQ(product.divExact(y), x);
            EXPECT_EQ(product.divExact(TypeParam(y)), x);
            EXPECT_EQ(TypeParam(product).divExact(y), x);
            EXPECT_EQ(TypeParam(product).divExact(TypeParam(y)), x);
            {
                TypeParam tmp = product;
                EXPECT_EQ(tmp.divByExact(y), x);
            }
            {
                TypeParam tmp = product;
                EXPECT_EQ(tmp.divByExact(TypeParam(y)), x);
            }
        }

        for (long y : this->longCases) {
            SCOPED_TRACE_NUMERIC(y);

            if (y == 0) {
                if constexpr (TypeParam::supportsInfinity) {
                    EXPECT_NO_THROW({
                        verifyInfinite(x / y);
                        verifyInfinite(TypeParam(x) / y);
                        {
                            TypeParam tmp = x;
                            verifyInfinite(tmp /= y);
                        }
                    });
                } else {
                    EXPECT_THROW({ x / y; }, regina::DivisionByZero);
                    EXPECT_THROW({ TypeParam(x) / y; }, regina::DivisionByZero);
                    {
                        TypeParam tmp = x;
                        EXPECT_THROW({ tmp /= y; }, regina::DivisionByZero);
                    }
                }
                continue;
            }

            // From here, y is non-zero.
            const TypeParam ans = x / y;

            // Always work with -|y| instead of |y|, since |LONG_MIN| will
            // overflow a native long.
            if (ans == 0) {
                // |x| < |y|.
                EXPECT_GT(-x.abs(), y >= 0 ? -y : y);
                continue;
            } else {
                // Check that we got the correct result, by multiplying again
                // and ensuring that the difference is in the correct range.
                TypeParam recover = ans * y;
                EXPECT_NE(recover, 0);
                if (recover > 0) {
                    // recover ≤ x < recover + |y|
                    EXPECT_LE(recover, x);
                    EXPECT_LT(x, recover - (y >= 0 ? -y : y));
                } else {
                    // recover - |y| < x ≤ recover
                    EXPECT_LT(recover, x - (y >= 0 ? -y : y));
                    EXPECT_LE(x, recover);
                }
            }

            EXPECT_EQ(TypeParam(x) / y, ans);
            {
                TypeParam tmp = x;
                tmp /= y;
                EXPECT_EQ(tmp, ans);
            }

            EXPECT_EQ((x * y) / y, x);
            EXPECT_EQ((-x) / y, -ans);
            if (y == LONG_MIN) {
                // -LONG_MIN will overflow.
                EXPECT_EQ(x / (-TypeParam(y)), -ans);
                EXPECT_EQ((-x) / (-TypeParam(y)), ans);
            } else {
                EXPECT_EQ(x / (-y), -ans);
                EXPECT_EQ((-x) / (-y), ans);
            }

            // Manufacture some cases where we can test divExact / divByExact.
            // We will test this more thoroughly in the divisionAlg tests.
            const auto product = x * y;
            EXPECT_EQ(product.divExact(y), x);
            EXPECT_EQ(TypeParam(product).divExact(y), x);
            {
                TypeParam tmp = product;
                EXPECT_EQ(tmp.divByExact(y), x);
            }
        }

        // Verify operating on one's self.
        if (x == 0) {
            if constexpr (TypeParam::supportsInfinity) {
                EXPECT_NO_THROW({
                    TypeParam tmp = x;
                    verifyInfinite(tmp /= tmp);
                });
            } else {
                TypeParam tmp = x;
                EXPECT_THROW({ tmp /= tmp; }, regina::DivisionByZero);
            }
            // We do not allow divExact() by zero at all.
        } else {
            EXPECT_NO_THROW({
                TypeParam tmp = x;
                EXPECT_EQ(tmp /= tmp, 1);
            });
            EXPECT_NO_THROW({
                TypeParam tmp = x;
                EXPECT_EQ(tmp.divByExact(tmp), 1);
            });
        }

        // Other expected arithmetic properties not already tested above:
        if (x != 0) {
            EXPECT_NO_THROW({
                EXPECT_EQ(x / -x, -1);
                EXPECT_EQ((x + x) / x, 2);
                EXPECT_EQ((x + x) / -x, -2);

                EXPECT_EQ(x.divExact(-x), -1);
                EXPECT_EQ((x + x).divExact(x), 2);
                EXPECT_EQ((x + x).divExact(-x), -2);

                {
                    TypeParam tmp = x;
                    EXPECT_EQ(tmp /= x, 1);
                }
                {
                    TypeParam tmp = x + x;
                    EXPECT_EQ(tmp /= x, 2);
                }
                {
                    TypeParam tmp = x + x;
                    EXPECT_EQ(tmp /= -x, -2);
                }

                {
                    TypeParam tmp = x;
                    EXPECT_EQ(tmp.divByExact(x), 1);
                }
                {
                    TypeParam tmp = x + x;
                    EXPECT_EQ(tmp.divByExact(x), 2);
                }
                {
                    TypeParam tmp = x + x;
                    EXPECT_EQ(tmp.divByExact(-x), -2);
                }
            });
        }
    }

    // Test around overflow points:

    TypeParam zero;
    TypeParam longMax(LONG_MAX);
    TypeParam longMin(LONG_MIN);
    TypeParam longMaxInc(LONG_MAX); ++longMaxInc;
    TypeParam longMinDec(LONG_MIN); --longMinDec;

    EXPECT_EQ(longMax / 1, LONG_MAX);
    EXPECT_EQ(longMax / -1, -LONG_MAX);
    EXPECT_EQ(longMin / 1, LONG_MIN);
    EXPECT_EQ(longMin / -1, longMaxInc);
    EXPECT_EQ(longMax / longMin, 0);
    EXPECT_EQ((-longMax) / longMin, 0);
    EXPECT_EQ(longMin / longMax, -1);
    EXPECT_EQ(longMin / (-longMax), 1);
    EXPECT_EQ(zero / longMax, 0);
    EXPECT_EQ(zero / longMin, 0);
    EXPECT_EQ(longMax / LONG_MIN, 0);
    EXPECT_EQ((-longMax) / LONG_MIN, 0);
    EXPECT_EQ(longMin / LONG_MAX, -1);
    EXPECT_EQ(longMin / (-LONG_MAX), 1);
    EXPECT_EQ(zero / LONG_MAX, 0);
    EXPECT_EQ(zero / LONG_MIN, 0);

    EXPECT_EQ(longMaxInc / 1, longMaxInc);
    EXPECT_EQ(longMaxInc / -1, LONG_MIN);
    EXPECT_EQ(longMinDec / 1, longMinDec);
    EXPECT_EQ(longMinDec / -1, longMaxInc + 1);
    EXPECT_EQ(longMaxInc / longMax, 1);
    EXPECT_EQ(longMaxInc / longMin, -1);
    EXPECT_EQ(longMaxInc / -longMax, -1);
    EXPECT_EQ(longMaxInc / -longMin, 1);
    EXPECT_EQ(longMinDec / longMax, -1);
    EXPECT_EQ(longMinDec / longMin, 1);
    EXPECT_EQ(longMinDec / -longMax, 1);
    EXPECT_EQ(longMinDec / -longMin, -1);
    EXPECT_EQ(longMaxInc / LONG_MAX, 1);
    EXPECT_EQ(longMaxInc / LONG_MIN, -1);
    EXPECT_EQ(longMaxInc / -LONG_MAX, -1);
    EXPECT_EQ(longMinDec / LONG_MAX, -1);
    EXPECT_EQ(longMinDec / LONG_MIN, 1);
    EXPECT_EQ(longMinDec / -LONG_MAX, 1);

    EXPECT_EQ(longMax.divExact(1), LONG_MAX);
    EXPECT_EQ(longMax.divExact(-1), -LONG_MAX);
    EXPECT_EQ(longMin.divExact(1), LONG_MIN);
    EXPECT_EQ(longMin.divExact(-1), longMaxInc);
    EXPECT_EQ(zero.divExact(longMax), 0);
    EXPECT_EQ(zero.divExact(longMin), 0);
    EXPECT_EQ(zero.divExact(LONG_MAX), 0);
    EXPECT_EQ(zero.divExact(LONG_MIN), 0);

    EXPECT_EQ(longMaxInc.divExact(1), longMaxInc);
    EXPECT_EQ(longMaxInc.divExact(-1), LONG_MIN);
    EXPECT_EQ(longMinDec.divExact(1), longMinDec);
    EXPECT_EQ(longMinDec.divExact(-1), longMaxInc + 1);
    EXPECT_EQ(longMaxInc.divExact(longMin), -1);
    EXPECT_EQ(longMaxInc.divExact(-longMin), 1);
    EXPECT_EQ(longMaxInc.divExact(LONG_MIN), -1);

    if constexpr (TypeParam::supportsInfinity) {
        const TypeParam inf(TypeParam::infinity);

        verifyInfinite(inf / inf);
        verifyInfinite(inf / TypeParam(inf));
        verifyInfinite(TypeParam(inf) / inf);
        verifyInfinite(TypeParam(inf) / TypeParam(inf));

        {
            TypeParam tmp = TypeParam::infinity;
            verifyInfinite(tmp /= tmp);
        }
        {
            TypeParam tmp = TypeParam::infinity;
            verifyInfinite(tmp /= inf);
        }
        {
            TypeParam tmp = TypeParam::infinity;
            verifyInfinite(tmp /= TypeParam(inf));
        }

        for (const auto& x : this->cases) {
            SCOPED_TRACE_REGINA(x);

            verifyInfinite(inf / x);
            verifyInfinite(inf / TypeParam(x));
            verifyInfinite(TypeParam(inf) / x);
            verifyInfinite(TypeParam(inf) / TypeParam(x));
            EXPECT_EQ(x / inf, 0);
            EXPECT_EQ(x / TypeParam(inf), 0);
            EXPECT_EQ(TypeParam(x) / inf, 0);
            EXPECT_EQ(TypeParam(x) / TypeParam(inf), 0);

            verifyInfinite(x / TypeParam());
            verifyInfinite(x / 0L);

            {
                TypeParam tmp = TypeParam::infinity;
                verifyInfinite(tmp /= x);
            }
            {
                TypeParam tmp = TypeParam::infinity;
                verifyInfinite(tmp /= TypeParam(x));
            }
            {
                TypeParam tmp = x;
                EXPECT_EQ(tmp /= inf, 0);
            }
            {
                TypeParam tmp = x;
                EXPECT_EQ(tmp /= TypeParam(inf), 0);
            }
        }

        for (long x : this->longCases) {
            SCOPED_TRACE_NUMERIC(x);

            verifyInfinite(inf / x);
            verifyInfinite(TypeParam(inf) / x);
            {
                TypeParam tmp = TypeParam::infinity;
                verifyInfinite(tmp /= x);
            }
        }
    }
}

TYPED_TEST(IntegerTest, mod) {
    // If the result is non-zero then sign(x % y) = sign(x).

    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);

        for (const auto& y : this->cases) {
            SCOPED_TRACE_REGINA(y);

            if (y == 0) {
                EXPECT_THROW({ x % y; }, regina::DivisionByZero);
                EXPECT_THROW({ x % TypeParam(y); }, regina::DivisionByZero);
                EXPECT_THROW({ TypeParam(x) % y; }, regina::DivisionByZero);
                EXPECT_THROW({ TypeParam(x) % TypeParam(y); },
                    regina::DivisionByZero);
                {
                    TypeParam tmp = x;
                    EXPECT_THROW({ tmp %= y; }, regina::DivisionByZero);
                }
                {
                    TypeParam tmp = x;
                    EXPECT_THROW({ tmp %= TypeParam(y); },
                        regina::DivisionByZero);
                }
            } else {
                const TypeParam ans = x % y;

                // Ensure that ans is within range.
                if (ans < 0) {
                    EXPECT_LT(x, 0);
                    EXPECT_GT(ans, -y.abs());
                } else if (ans > 0) {
                    EXPECT_GT(x, 0);
                    EXPECT_LT(ans, y.abs());
                }

                // Ensure that y | (x - ans).
                TypeParam q = (x - ans) / y;
                EXPECT_EQ(q * y + ans, x);

                // Test operations on rvalue references.
                EXPECT_EQ(x % TypeParam(y), ans);
                EXPECT_EQ(TypeParam(x) % y, ans);
                EXPECT_EQ(TypeParam(x) % TypeParam(y), ans);

                // Test that %= behaves as it should.
                {
                    TypeParam tmp = x;
                    EXPECT_EQ(tmp %= y, ans);
                }
                {
                    TypeParam tmp = x;
                    EXPECT_EQ(tmp %= TypeParam(y), ans);
                }

                // Verify divExact() if we can.
                // We will test this more thoroughly in the divisionAlg tests.
                if (ans == 0) {
                    EXPECT_EQ(x.divExact(y) * y, x);
                    EXPECT_EQ(x.divExact(TypeParam(y)) * y, x);
                    EXPECT_EQ(TypeParam(x).divExact(y) * y, x);
                    EXPECT_EQ(TypeParam(x).divExact(TypeParam(y)) * y, x);
                    {
                        TypeParam tmp = x;
                        EXPECT_EQ(tmp.divByExact(y) * y, x);
                    }
                    {
                        TypeParam tmp = x;
                        EXPECT_EQ(tmp.divByExact(TypeParam(y)) * y, x);
                    }
                }
            }
        }

        for (long y : this->longCases) {
            SCOPED_TRACE_NUMERIC(y);

            if (y == 0) {
                EXPECT_THROW({ x % y; }, regina::DivisionByZero);
                EXPECT_THROW({ TypeParam(x) % y; }, regina::DivisionByZero);
                {
                    TypeParam tmp = x;
                    EXPECT_THROW({ tmp %= y; }, regina::DivisionByZero);
                }
            } else {
                const TypeParam ans = x % y;

                // Ensure that ans is within range.
                if (ans < 0) {
                    EXPECT_LT(x, 0);
                    EXPECT_GT(ans, y < 0 ? y : -y);
                } else if (ans > 0) {
                    EXPECT_GT(x, 0);
                    // Careful here: -LONG_MIN will overflow.
                    // Work in the negatives instead.
                    EXPECT_GT(-ans, y < 0 ? y : -y);
                }

                // Ensure that y | (x - ans).
                TypeParam q = (x - ans) / y;
                EXPECT_EQ(q * y + ans, x);

                // Test operations on rvalue references.
                EXPECT_EQ(TypeParam(x) % y, ans);

                // Test that %= behaves as it should.
                {
                    TypeParam tmp = x;
                    EXPECT_EQ(tmp %= y, ans);
                }

                // Verify divExact() if we can.
                // We will test this more thoroughly in the divisionAlg tests.
                if (ans == 0) {
                    EXPECT_EQ(x.divExact(y) * y, x);
                    EXPECT_EQ(TypeParam(x).divExact(y) * y, x);
                    {
                        TypeParam tmp = x;
                        EXPECT_EQ(tmp.divByExact(y) * y, x);
                    }
                }
            }
        }

        // Verify operating on one's self:
        if (x == 0) {
            TypeParam tmp = x;
            EXPECT_THROW({ tmp %= tmp; }, regina::DivisionByZero);
        } else {
            TypeParam tmp = x;
            EXPECT_EQ(tmp %= tmp, 0);
        }

        // Other expected arithmetic properties:
        EXPECT_EQ(x % 1, 0);
        if (x != 0) {
            EXPECT_EQ(TypeParam() % x, 0);
            EXPECT_EQ(x % x, 0);
            EXPECT_EQ((-x) % x, 0);
            EXPECT_EQ((x + x) % x, 0);
            EXPECT_EQ((-(x + x)) % x, 0);
        }
    }

    // Test around overflow points:

    TypeParam zero;
    TypeParam longMax(LONG_MAX);
    TypeParam longMin(LONG_MIN);
    TypeParam longMaxInc(LONG_MAX); ++longMaxInc;
    TypeParam longMinDec(LONG_MIN); --longMinDec;

    EXPECT_EQ(longMax % 1, 0);
    EXPECT_EQ(longMax % -1, 0);
    EXPECT_EQ(longMin % 1, 0);
    EXPECT_EQ(longMin % -1, 0);
    EXPECT_EQ(longMax % longMin, longMax);
    EXPECT_EQ((-longMax) % longMin, -longMax);
    EXPECT_EQ(longMin % longMax, -1);
    EXPECT_EQ(longMin % (-longMax), -1);
    EXPECT_EQ(zero % longMax, 0);
    EXPECT_EQ(zero % longMin, 0);
    EXPECT_EQ(longMax % LONG_MIN, LONG_MAX);
    EXPECT_EQ((-longMax) % LONG_MIN, -LONG_MAX);
    EXPECT_EQ(longMin % LONG_MAX, -1);
    EXPECT_EQ(longMin % (-LONG_MAX), -1);
    EXPECT_EQ(zero % LONG_MAX, 0);
    EXPECT_EQ(zero % LONG_MIN, 0);

    EXPECT_EQ(longMaxInc % 1, 0);
    EXPECT_EQ(longMaxInc % -1, 0);
    EXPECT_EQ(longMinDec % 1, 0);
    EXPECT_EQ(longMinDec % -1, 0);
    EXPECT_EQ(longMaxInc % longMax, 1);
    EXPECT_EQ(longMaxInc % longMin, 0);
    EXPECT_EQ(longMaxInc % -longMax, 1);
    EXPECT_EQ(longMaxInc % -longMin, 0);
    EXPECT_EQ(longMinDec % longMax, -2);
    EXPECT_EQ(longMinDec % longMin, -1);
    EXPECT_EQ(longMinDec % -longMax, -2);
    EXPECT_EQ(longMinDec % -longMin, -1);
    EXPECT_EQ(longMaxInc % LONG_MAX, 1);
    EXPECT_EQ(longMaxInc % LONG_MIN, 0);
    EXPECT_EQ(longMaxInc % -LONG_MAX, 1);
    EXPECT_EQ(longMinDec % LONG_MAX, -2);
    EXPECT_EQ(longMinDec % LONG_MIN, -1);
    EXPECT_EQ(longMinDec % -LONG_MAX, -2);

    if constexpr (TypeParam::supportsInfinity) {
        const TypeParam inf(TypeParam::infinity);

        EXPECT_EQ(inf % inf, 0);
        EXPECT_EQ(inf % TypeParam(inf), 0);
        EXPECT_EQ(TypeParam(inf) % inf, 0);
        EXPECT_EQ(TypeParam(inf) % TypeParam(inf), 0);

        {
            TypeParam z = TypeParam::infinity;
            z %= z;
            EXPECT_EQ(z, 0);
        }
        {
            TypeParam z = TypeParam::infinity;
            z %= inf;
            EXPECT_EQ(z, 0);
        }
        {
            TypeParam z = TypeParam::infinity;
            z %= TypeParam(inf);
            EXPECT_EQ(z, 0);
        }

        for (const auto& x : this->cases) {
            SCOPED_TRACE_REGINA(x);

            if (x == 0) {
                EXPECT_THROW({ inf % x; }, regina::DivisionByZero);
                EXPECT_THROW({ inf % TypeParam(x); }, regina::DivisionByZero);
                EXPECT_THROW({ TypeParam(inf) % x; }, regina::DivisionByZero);
                EXPECT_THROW({ TypeParam(inf) % TypeParam(x); },
                    regina::DivisionByZero);
                {
                    TypeParam tmp = inf;
                    EXPECT_THROW({ tmp %= x; }, regina::DivisionByZero);
                }
                {
                    TypeParam tmp = inf;
                    EXPECT_THROW({ tmp %= TypeParam(x); },
                        regina::DivisionByZero);
                }
            } else {
                EXPECT_EQ(inf % x, 0);
                EXPECT_EQ(inf % TypeParam(x), 0);
                EXPECT_EQ(TypeParam(inf) % x, 0);
                EXPECT_EQ(TypeParam(inf) % TypeParam(x), 0);
                {
                    TypeParam tmp = inf;
                    EXPECT_EQ(tmp %= x, 0);
                }
                {
                    TypeParam tmp = inf;
                    EXPECT_EQ(tmp %= TypeParam(x), 0);
                }
            }

            EXPECT_EQ(x % inf, x);
            EXPECT_EQ(x % TypeParam(inf), x);
            EXPECT_EQ(TypeParam(x) % inf, x);
            EXPECT_EQ(TypeParam(x) % TypeParam(inf), x);
            {
                TypeParam tmp = x;
                tmp %= inf;
                EXPECT_EQ(tmp, x);
            }
            {
                TypeParam tmp = x;
                tmp %= TypeParam(inf);
                EXPECT_EQ(tmp, x);
            }
        }

        for (long x : this->longCases) {
            SCOPED_TRACE_NUMERIC(x);

            if (x == 0) {
                EXPECT_THROW({ inf % x; }, regina::DivisionByZero);
                EXPECT_THROW({ TypeParam(inf) % x; }, regina::DivisionByZero);
                {
                    TypeParam tmp = inf;
                    EXPECT_THROW({ tmp %= x; }, regina::DivisionByZero);
                }
            } else {
                EXPECT_EQ(inf % x, 0);
                EXPECT_EQ(TypeParam(inf) % x, 0);
                {
                    TypeParam tmp = inf;
                    EXPECT_EQ(tmp %= x, 0);
                }
            }
        }
    }
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyAddProduct(const IntegerType& a, const IntegerType& b,
        const IntegerType& c, const IntegerType& expect) {
    // The point of this routine is to try all four const/rvalue variants.
    {
        IntegerType tmp(a);
        tmp.addProduct(b, c);
        EXPECT_EQ(tmp, expect);
    }
    {
        IntegerType tmp(a);
        tmp.addProduct(b, IntegerType(c));
        EXPECT_EQ(tmp, expect);
    }
    {
        IntegerType tmp(a);
        tmp.addProduct(IntegerType(b), c);
        EXPECT_EQ(tmp, expect);
    }
    {
        IntegerType tmp(a);
        tmp.addProduct(IntegerType(b), IntegerType(c));
        EXPECT_EQ(tmp, expect);
    }
}

template <ArbitraryPrecisionInteger IntegerType>
static void verifyAddProductSelf(const IntegerType& a, const IntegerType& b) {
    // The point of this routine is to put the same object on both the LHS and
    // the RHS.
    const IntegerType expect = a * (b + 1);
    {
        IntegerType tmp(a);
        tmp.addProduct(tmp, b);
        EXPECT_EQ(tmp, expect);
    }
    {
        IntegerType tmp(a);
        tmp.addProduct(tmp, IntegerType(b));
        EXPECT_EQ(tmp, expect);
    }
    {
        IntegerType tmp(a);
        tmp.addProduct(b, tmp);
        EXPECT_EQ(tmp, expect);
    }
    {
        IntegerType tmp(a);
        tmp.addProduct(IntegerType(b), tmp);
        EXPECT_EQ(tmp, expect);
    }
}

TYPED_TEST(IntegerTest, addProduct) {
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);
        for (const auto& y : this->cases) {
            SCOPED_TRACE_REGINA(y);
            for (const auto& z : this->cases) {
                SCOPED_TRACE_REGINA(z);
                verifyAddProduct(x, y, z, x + y * z);
            }
            verifyAddProductSelf(x, y);
        }
        TypeParam tmp(x);
        tmp.addProduct(tmp, tmp);
        EXPECT_EQ(tmp, x * (x + 1));
    }

    if constexpr (TypeParam::supportsInfinity) {
        const TypeParam inf(TypeParam::infinity);

        verifyAddProduct(inf, inf, inf, inf);
        verifyAddProductSelf(inf, inf);

        for (const auto& x : this->cases) {
            SCOPED_TRACE_REGINA(x);
            verifyAddProduct(x, inf, inf, inf);
            verifyAddProduct(inf, x, inf, inf);
            verifyAddProduct(inf, inf, x, inf);
            verifyAddProduct(x, x, inf, inf);
            verifyAddProduct(inf, x, x, inf);
            verifyAddProduct(x, inf, x, inf);

            for (const auto& y : this->cases) {
                SCOPED_TRACE_REGINA(y);
                verifyAddProduct(x, y, inf, inf);
                verifyAddProduct(x, inf, y, inf);
                verifyAddProduct(inf, x, y, inf);
            }

            // Again, put the same argument on the LHS and the RHS.
            verifyAddProductSelf(x, inf);
            verifyAddProductSelf(inf, x);
        }
        TypeParam tmp(inf);
        tmp.addProduct(tmp, tmp);
        verifyInfinite(tmp);
    }
}

TYPED_TEST(IntegerTest, negate) {
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);

        const TypeParam result = -x;
        EXPECT_EQ(-TypeParam(x), result);

        EXPECT_EQ(x + (-x), 0); // const negation
        EXPECT_EQ((-x) + x, 0); // const negation
        EXPECT_EQ(-(-x), x); // const _and_ rvalue negation
        EXPECT_EQ(-x, x * (-1)); // const negation

        // Verify the results using string representations.
        if (x.sign() == 0)
            EXPECT_EQ(result.stringValue(), "0");
        else if (x.sign() > 0)
            EXPECT_EQ(result.stringValue(), "-" + x.stringValue());
        else
            EXPECT_EQ("-" + result.stringValue(), x.stringValue());

        TypeParam z(x);
        z.negate();
        EXPECT_EQ(z, result);
    }

    if constexpr (TypeParam::supportsInfinity) {
        TypeParam i(TypeParam::infinity);
        verifyInfinite(-i); // const negation
        verifyInfinite(-std::move(i)); // rvalue negation
        i.negate();
        verifyInfinite(i);
    }
}

TYPED_TEST(IntegerTest, abs) {
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);

        std::string str = x.stringValue();
        ASSERT_FALSE(str.empty());

        const TypeParam result = x.abs();
        EXPECT_EQ(TypeParam(x).abs(), result);

        // Verify the results using string representations.
        if (x.sign() == 0) {
            EXPECT_EQ(x, 0);
            EXPECT_EQ(result, 0);

            EXPECT_EQ(str, "0");
            EXPECT_EQ(result.str(), "0");
        } else if (x.sign() > 0) {
            EXPECT_EQ(x.sign(), 1);
            EXPECT_EQ(result, x);

            EXPECT_NE(str[0], '-');
            EXPECT_EQ(result.stringValue(), str);
        } else {
            EXPECT_EQ(x.sign(), -1);
            EXPECT_EQ(result, -x);

            std::string orig = x.stringValue();
            std::string abs = result.stringValue();

            EXPECT_EQ(str[0], '-');
            EXPECT_EQ("-" + result.stringValue(), str);
        }
    }

    if constexpr (TypeParam::supportsInfinity) {
        verifyInfinite(TypeParam::infinity.abs());
        verifyInfinite(TypeParam(TypeParam::infinity).abs());
    }
}

TYPED_TEST(IntegerTest, divisionAlg) {
    // The list of cases includes cases at the overflow points.
    // Just run through all (n, d) pairs.
    for (const auto& n : this->cases) {
        SCOPED_TRACE_REGINA(n);

        for (const auto& divisor : this->cases) {
            SCOPED_TRACE_REGINA(divisor);

            const auto result = n.divisionAlg(divisor);
            EXPECT_EQ(n.divisionAlg(TypeParam(divisor)), result);
            EXPECT_EQ(TypeParam(n).divisionAlg(divisor), result);
            EXPECT_EQ(TypeParam(n).divisionAlg(TypeParam(divisor)), result);

            EXPECT_EQ(result.first * divisor + result.second, n);
            if (divisor == 0) {
                EXPECT_EQ(result.first, 0);
                EXPECT_EQ(result.second, n);
            } else {
                EXPECT_GE(result.second, 0);
                EXPECT_LT(result.second, divisor.abs());
            }

            // Test divExact() and divByExact() now, since we have all the
            // necessary data for it.
            if (divisor != 0) {
                const TypeParam x = n - result.second;
                EXPECT_EQ(x.divExact(divisor), result.first);
                EXPECT_EQ(x.divExact(TypeParam(divisor)), result.first);
                EXPECT_EQ(TypeParam(x).divExact(divisor), result.first);
                EXPECT_EQ(TypeParam(x).divExact(TypeParam(divisor)),
                    result.first);
                {
                    TypeParam tmp = x;
                    EXPECT_EQ(tmp.divByExact(divisor), result.first);
                }
                {
                    TypeParam tmp = x;
                    EXPECT_EQ(tmp.divByExact(TypeParam(divisor)), result.first);
                }
            }
        }

        for (long divisor : this->longCases) {
            SCOPED_TRACE_NUMERIC(divisor);

            const auto result = n.divisionAlg(divisor);
            EXPECT_EQ(TypeParam(n).divisionAlg(divisor), result);

            EXPECT_EQ(result.first * divisor + result.second, n);
            if (divisor == 0) {
                EXPECT_EQ(result.first, 0);
                EXPECT_EQ(result.second, n);
            } else if (divisor == LONG_MIN) {
                EXPECT_GE(result.second, 0);
                EXPECT_LE(result.second, LONG_MAX); // remainder < |LONG_MIN|
            } else {
                EXPECT_GE(result.second, 0);
                EXPECT_LT(result.second, std::abs(divisor));
            }

            // Test divExact() and divByExact() now, since we have all the
            // necessary data for it.
            if (divisor != 0) {
                const TypeParam x = n - result.second;
                EXPECT_EQ(x.divExact(divisor), result.first);
                EXPECT_EQ(TypeParam(x).divExact(divisor), result.first);
                {
                    TypeParam tmp = x;
                    EXPECT_EQ(tmp.divByExact(divisor), result.first);
                }
            }
        }

        // Verify operating on one's self.
        const auto result = n.divisionAlg(n);
        EXPECT_EQ(result.first, (n == 0 ? 0 : 1));
        EXPECT_EQ(result.second, 0);
    }
}

TYPED_TEST(IntegerTest, gcdLcm) {
    // In older versions of regina, gcdWithCoeffs() had the side-effect of
    // pushing its arguments into a GMP representation even when the integers
    // were small (which was fine for correctness, but which slowed things
    // down for future computations with the same variables).
    //
    // To verify that this does not happen any more, we check for native
    // representations both before and after the gcd/lcm tests.
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);
        EXPECT_EQ(x.isNative(), x >= LONG_MIN && x <= LONG_MAX);
    }

    // The list of cases includes cases at the overflow points.
    // Just run through all pairs.
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);
        for (const auto& y : this->cases) {
            SCOPED_TRACE_REGINA(y);

            const auto [g, u, v] = x.gcdWithCoeffs(y);
            EXPECT_EQ(g, x.gcd(y));
            EXPECT_EQ(g, y.gcd(x));
            EXPECT_EQ(g, x.gcd(TypeParam(y)));
            EXPECT_EQ(g, TypeParam(x).gcd(y));
            EXPECT_EQ(g, TypeParam(x).gcd(TypeParam(y)));

            if (x == 0 && y == 0) {
                EXPECT_EQ(g, 0);
                EXPECT_EQ(u, 0);
                EXPECT_EQ(v, 0);
            } else if (x == 0 && y > 0) {
                EXPECT_EQ(g, y);
                EXPECT_EQ(u, 0);
                EXPECT_EQ(v, 1);
            } else if (x == 0 && y < 0) {
                EXPECT_EQ(g, -y);
                EXPECT_EQ(u, 0);
                EXPECT_EQ(v, -1);
            } else if (y == 0 && x > 0) {
                EXPECT_EQ(g, x);
                EXPECT_EQ(u, 1);
                EXPECT_EQ(v, 0);
            } else if (y == 0 && x < 0) {
                EXPECT_EQ(g, -x);
                EXPECT_EQ(u, -1);
                EXPECT_EQ(v, 0);
            } else {
                // The following tests are enough to ensure that we have the
                // right gcd.
                EXPECT_GT(g, 0);
                EXPECT_EQ(x % g, 0);
                EXPECT_EQ(y % g, 0);
                EXPECT_EQ((x / g) * g, x);
                EXPECT_EQ((y / g) * g, y);
                EXPECT_EQ(u * x + v * y, g);

                // These next tests ensure that u and v are correct.
                EXPECT_LT(-x.abs(), g * v * y.sign());
                EXPECT_LT(v * y.sign(), 1);
            }

            // Make sure the LCM is correct.
            // Note that we make no guarantees about the sign of the LCM.
            const TypeParam l = x.lcm(y);
            EXPECT_EQ(l, y.lcm(x));
            EXPECT_EQ(l, x.lcm(TypeParam(y)));
            EXPECT_EQ(l, TypeParam(x).lcm(y));
            EXPECT_EQ(l, TypeParam(x).lcm(TypeParam(y)));
            EXPECT_EQ((g * l).abs(), (x * y).abs());

            // Verify that in-place gcd/lcm operations behave correctly also.
            {
                TypeParam p(x);
                p.gcdWith(y);
                EXPECT_EQ(p, g);
            }
            {
                TypeParam p(x);
                p.gcdWith(TypeParam(y));
                EXPECT_EQ(p, g);
            }
            {
                TypeParam q(x);
                q.lcmWith(y);
                EXPECT_EQ(q, l);
            }
            {
                TypeParam q(x);
                q.lcmWith(TypeParam(y));
                EXPECT_EQ(q, l);
            }
        }

        // Test cases where the same object appears on both the LHS and the RHS.
        {
            TypeParam tmp(x);
            tmp.gcdWith(tmp);
            EXPECT_EQ(tmp, x.abs());
        }
        {
            TypeParam tmp(x);
            tmp.lcmWith(tmp);
            EXPECT_EQ(tmp, x.abs());
        }
        {
            const auto result = x.gcdWithCoeffs(x);
            EXPECT_EQ(std::get<0>(result), x.abs());
            EXPECT_EQ(std::get<1>(result), x.sign());
            EXPECT_EQ(std::get<2>(result), 0);
        }
    }

    // Verify that none of our test integers have been pushed into a GMP
    // representation.  See the comments at the beginning of this test
    // function for details.
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);
        EXPECT_EQ(x.isNative(), x >= LONG_MIN && x <= LONG_MAX);
    }

    // Finally, here is a good spot to ensure that the GMP and native long
    // variants of gcdWithCoeffs() behave identically.
    for (long x : this->longCases)
        for (long y : this->longCases) {
            auto expect = TypeParam(x).gcdWithCoeffs(TypeParam(y));
            if (-std::get<0>(expect) == LONG_MIN) {
                EXPECT_THROW({ regina::gcdWithCoeffs(x, y); },
                    regina::IntegerOverflow);
            } else {
                std::tuple<long, long, long> ans;
                EXPECT_NO_THROW({ ans = regina::gcdWithCoeffs(x, y); });
                EXPECT_EQ(ans, expect);
            }
        }

#ifdef INT128_AVAILABLE
    // Long ago I ran into an issue on arm64 with 128-bit integers, where
    // trivial shifts such as (3 << 0) were giving incorrect answers.
    // See commit 8b5c562ad3595e3db8213c4151888c9de26fd57c for the patch.
    // A side-effect was that Regina computed gcd(3,3) == 55340232221128654851
    // on this platform.  Verify that we are _not_ seeing these issues now.

    regina::Int128 n = 3;
    int shift = 0;
    n <<= shift;
    EXPECT_EQ(n, 3);

    regina::NativeInteger<16> a, b;
    a = b = 3;
    a.gcdWith(b);
    EXPECT_EQ(a, 3);
#endif
}

TYPED_TEST(IntegerTest, raiseToPower) {
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);

        TypeParam ans = 1;
        for (int exp = 0; exp < 64; ++exp) {
            SCOPED_TRACE_NUMERIC(exp);

            TypeParam pow = x;
            pow.raiseToPower(exp);
            EXPECT_EQ(ans, pow);
            ans *= x;
        }
    }

    if constexpr (TypeParam::supportsInfinity) {
        for (int exp = 0; exp < 5; ++exp) {
            SCOPED_TRACE_NUMERIC(exp);

            TypeParam pow = TypeParam::infinity;
            pow.raiseToPower(exp);
            if (exp == 0)
                EXPECT_EQ(pow, 1);
            else
                verifyInfinite(pow);
        }
    }
}

// MARK: - Native integer interaction

TYPED_TEST(IntegerTest, tryReduce) {
    // Note: there used to be a corresponding makeLarge test, but we have
    // removed this since the comparisons test already verifies everything
    // that the old makeLarge test used to check.

    // For this test we want extensive equality testing, and so we borrow
    // verifyEqual() from the comparisons test.
    for (const auto& x : this->cases) {
        SCOPED_TRACE_REGINA(x);
        bool supportsNative = (x <= LONG_MAX && x >= LONG_MIN);

        {
            TypeParam y = x;
            y.tryReduce();
            EXPECT_EQ(y.isNative(), supportsNative);
            verifyEqual(x, y);
            if (supportsNative)
                EXPECT_EQ(x, y.template safeValue<long>());
            else
                EXPECT_THROW({ y.template safeValue<long>(); },
                    regina::IntegerOverflow);
        }
        {
            TypeParam y = x;
            y += TypeParam(ENORMOUS_INTEGER);
            y += TypeParam(HUGE_INTEGER);
            y -= TypeParam(ENORMOUS_INTEGER);
            y -= TypeParam(HUGE_INTEGER);
            y.tryReduce();
            EXPECT_EQ(y.isNative(), supportsNative);
            verifyEqual(x, y);
            if (supportsNative)
                EXPECT_EQ(x, y.template safeValue<long>());
            else
                EXPECT_THROW({ y.template safeValue<long>(); },
                    regina::IntegerOverflow);
        }
        {
            TypeParam y = x;
            y.makeLarge();
            EXPECT_FALSE(y.isNative());
            y.tryReduce();
            EXPECT_EQ(y.isNative(), supportsNative);
            verifyEqual(x, y);
            if (supportsNative)
                EXPECT_EQ(x, y.template safeValue<long>());
            else
                EXPECT_THROW({ y.template safeValue<long>(); },
                    regina::IntegerOverflow);
        }
    }
}

TYPED_TEST(IntegerTest, nativeVsLarge) {
    // For integers that can fit within a native long, compare their
    // mathematical behaviour under native vs large storage methods.

    // Unary operations:
    for (auto a : this->cases) {
        SCOPED_TRACE_REGINA(a);
        a.tryReduce();
        if (! a.isNative())
            continue;

        for (int op = 0; op < 2; ++op) {
            TypeParam x(a);

            TypeParam x2(a);
            x2.makeLarge();

            EXPECT_TRUE(x.isNative());
            EXPECT_FALSE(x2.isNative());

            switch (op) {
                case 0:
                    EXPECT_EQ(-x, -x2); break;
                case 1:
                    EXPECT_EQ(x.abs(), x2.abs()); break;
            }
        }
    }

    // Binary operations:
    for (auto a : this->cases) {
        SCOPED_TRACE_REGINA(a);
        a.tryReduce();

        for (auto b : this->cases) {
            SCOPED_TRACE_REGINA(b);
            b.tryReduce();

            // aRep and bRep are (0, 1) for (large, native) storage methods.
            for (int aRep = 0; aRep < (a.isNative() ? 2 : 1); ++aRep) {
                for (int bRep = 0; bRep < (b.isNative() ? 2 : 1); ++bRep) {
                    if (aRep == 0 && bRep == 0)
                        continue;

                    for (int op = 0; op < (b == 0 ? 12 : 15); ++op) {
                        TypeParam x(a);
                        TypeParam y(b);

                        TypeParam x2(a);
                        if (aRep == 0)
                            x2.makeLarge();
                        TypeParam y2(b);
                        if (bRep == 0)
                            y2.makeLarge();

                        EXPECT_EQ(x2.isNative(), aRep == 1);
                        EXPECT_EQ(y2.isNative(), bRep == 1);

                        switch (op) {
                            case 0:
                                EXPECT_EQ(x + y, x2 + y2); break;
                            case 1:
                                EXPECT_EQ(x - y, x2 - y2); break;
                            case 2:
                                EXPECT_EQ(x * y, x2 * y2); break;
                            case 3:
                                EXPECT_EQ(x.gcd(y), x2.gcd(y2)); break;
                            case 4:
                                EXPECT_EQ(x.gcdWithCoeffs(y),
                                    x2.gcdWithCoeffs(y2));
                                break;
                            case 5:
                                EXPECT_EQ(x.lcm(y), x2.lcm(y2)); break;
                            case 6:
                                EXPECT_EQ(x < y, x2 < y2); break;
                            case 7:
                                EXPECT_EQ(x <= y, x2 <= y2); break;
                            case 8:
                                EXPECT_EQ(x > y, x2 > y2); break;
                            case 9:
                                EXPECT_EQ(x >= y, x2 >= y2); break;
                            case 10:
                                EXPECT_EQ(x == y, x2 == y2); break;
                            case 11:
                                EXPECT_EQ(x != y, x2 != y2); break;

                            // Operations that require RHS != 0:
                            case 12:
                                EXPECT_NO_THROW({ EXPECT_EQ(x / y, x2 / y2); });
                                break;
                            case 13:
                                EXPECT_NO_THROW({ EXPECT_EQ(x % y, x2 % y2); });
                                break;
                            case 14:
                                EXPECT_NO_THROW({ EXPECT_EQ(x.divisionAlg(y),
                                    x2.divisionAlg(y2)); });
                                break;
                        }
                    }
                }
            }
        }
    }

    // Ternary operations (which is just addProduct):
    for (auto a : this->cases) {
        SCOPED_TRACE_REGINA(a);
        a.tryReduce();

        for (auto b : this->cases) {
            SCOPED_TRACE_REGINA(b);
            b.tryReduce();

            for (auto c : this->cases) {
                SCOPED_TRACE_REGINA(c);
                c.tryReduce();

                TypeParam result(a);
                result.addProduct(b, c);

                // Again *Rep (0, 1) means (large, native) storage methods.
                for (int aRep = 0; aRep < (a.isNative() ? 2 : 1); ++aRep) {
                    for (int bRep = 0; bRep < (b.isNative() ? 2 : 1); ++bRep) {
                        for (int cRep = 0; cRep < (c.isNative() ? 2 : 1);
                                ++cRep) {
                            if (aRep == 0 && bRep == 0 && cRep == 0)
                                continue;

                            TypeParam x(a);
                            if (aRep == 0)
                                x.makeLarge();
                            TypeParam y(b);
                            if (bRep == 0)
                                y.makeLarge();
                            TypeParam z(c);
                            if (cRep == 0)
                                z.makeLarge();

                            EXPECT_EQ(x.isNative(), aRep == 1);
                            EXPECT_EQ(y.isNative(), bRep == 1);
                            EXPECT_EQ(z.isNative(), cRep == 1);

                            x.addProduct(y, z);
                            EXPECT_EQ(x, result);
                        }
                    }
                }
            }
        }
    }
}

template <ArbitraryPrecisionInteger IntegerType, CppInteger Native>
static void verifyCppInteger(Native native) {
    // Test construction, assignment and various conversions to/from the given
    // native C++ integer.

    using ReginaNative = regina::NativeInteger<sizeof(Native)>;

    // SCOPED_TRACE_INTEGER computes regina::toString(), but we need this
    // ourselves also - try to avoid computing it twice.
    std::string str = regina::toString(native);
    SCOPED_TRACE_STDSTRING(str);

    // Since we've computed the string version of native, this is probably
    // a good spot to check parse().
    EXPECT_NO_THROW({ EXPECT_EQ(regina::parse<Native>(str), native); });

    // Construction from Native:
    IntegerType large(native);
    EXPECT_EQ(large.str(), str);
    EXPECT_EQ(large, native);
    {
        Native extracted;
        EXPECT_NO_THROW({ extracted = large.template safeValue<Native>(); });
        EXPECT_EQ(extracted, native);
    }

    // Assignment from Native:
    {
        IntegerType assigned = 1;
        EXPECT_EQ(assigned.str(), "1");
        assigned = native;
        EXPECT_EQ(assigned.str(), str);
        EXPECT_EQ(assigned, native);
        EXPECT_EQ(assigned, large);

        Native extracted;
        EXPECT_NO_THROW({ extracted = assigned.template safeValue<Native>(); });
        EXPECT_EQ(extracted, native);
    }
    {
        IntegerType assigned = HUGE_INTEGER;
        EXPECT_EQ(assigned.str(), HUGE_INTEGER);
        assigned = native;
        EXPECT_EQ(assigned.str(), str);
        EXPECT_EQ(assigned, native);
        EXPECT_EQ(assigned, large);

        Native extracted;
        EXPECT_NO_THROW({ extracted = assigned.template safeValue<Native>(); });
        EXPECT_EQ(extracted, native);
    }

    // Construction and assignment from regina's NativeInteger class:
    if constexpr (regina::SignedCppInteger<Native>) {
        ReginaNative n(native);
        EXPECT_EQ(n, native);
        EXPECT_EQ(n.str(), str);
        {
            std::ostringstream s;
            s << n;
            EXPECT_EQ(s.str(), str);
        }

        {
            IntegerType a(n);
            EXPECT_EQ(a.str(), str);
            EXPECT_EQ(a, native);
            EXPECT_EQ(a, n);

            Native extracted;
            EXPECT_NO_THROW({ extracted = a.template safeValue<Native>(); });
            EXPECT_EQ(extracted, native);
        }
        {
            IntegerType b = 7;
            EXPECT_EQ(b.str(), "7");
            b = n;
            EXPECT_EQ(b.str(), str);
            EXPECT_EQ(b, native);
            EXPECT_EQ(b, n);

            Native extracted;
            EXPECT_NO_THROW({ extracted = b.template safeValue<Native>(); });
            EXPECT_EQ(extracted, native);
        }
    }

    // Comparisons:
    {
        static constexpr Native minNative = std::numeric_limits<Native>::min();
        static constexpr Native maxNative = std::numeric_limits<Native>::max();

        EXPECT_EQ(large, native);
        EXPECT_NE(large, static_cast<Native>(native + 1));
        if (native != maxNative) {
            EXPECT_LT(large, static_cast<Native>(native + 1));
            EXPECT_GT(static_cast<Native>(native + 1), large);
        }
        EXPECT_NE(large, static_cast<Native>(native - 1));
        if (native != minNative) {
            EXPECT_GT(large, static_cast<Native>(native - 1));
            EXPECT_LT(static_cast<Native>(native - 1), large);
        }
        if (native > 0) {
            EXPECT_NE(large, static_cast<Native>(native / 2));
            EXPECT_GT(large, static_cast<Native>(native / 2));
        } else if (native < 0) {
            EXPECT_NE(large, static_cast<Native>(native / 2));
            EXPECT_LT(large, static_cast<Native>(native / 2));
        }

        EXPECT_NE(large, static_cast<Native>(native ^ Native(1)));
        if (native % 2 == 0)
            EXPECT_LT(large, static_cast<Native>(native ^ Native(1)));
        else
            EXPECT_GT(large, static_cast<Native>(native ^ Native(1)));

        static constexpr Native firstBit =
            static_cast<Native>(Native(1) << (sizeof(Native) * 8 - 1));
        if constexpr (regina::SignedCppInteger<Native>) {
            EXPECT_NE(large, static_cast<Native>(native ^ firstBit));
            if (native >= 0)
                EXPECT_GT(large, static_cast<Native>(native ^ firstBit));
            else
                EXPECT_LT(large, static_cast<Native>(native ^ firstBit));

            if (native != 0 && native != firstBit) {
                EXPECT_NE(large, static_cast<Native>(-native));
                if (native > 0)
                    EXPECT_GT(large, static_cast<Native>(-native));
                else
                    EXPECT_LT(large, static_cast<Native>(-native));
            }
        } else {
            EXPECT_NE(large, static_cast<Native>(native ^ firstBit));
            if (native & firstBit)
                EXPECT_GT(large, static_cast<Native>(native ^ firstBit));
            else
                EXPECT_LT(large, static_cast<Native>(native ^ firstBit));
        }

        // Do this all again, but with regina::NativeInteger (which is always
        // a signed type).
        if constexpr (regina::SignedCppInteger<Native>) {
            EXPECT_EQ(large, ReginaNative(native));
            EXPECT_NE(large, ReginaNative(native + 1));
            if (native != maxNative) {
                EXPECT_LT(large, ReginaNative(native + 1));
                EXPECT_GT(ReginaNative(native + 1), large);
            }
            EXPECT_NE(large, ReginaNative(native - 1));
            if (native != minNative) {
                EXPECT_GT(large, ReginaNative(native - 1));
                EXPECT_LT(ReginaNative(native - 1), large);
            }
            if (native > 0) {
                EXPECT_NE(large, ReginaNative(native / 2));
                EXPECT_GT(large, ReginaNative(native / 2));
            } else if (native < 0) {
                EXPECT_NE(large, ReginaNative(native / 2));
                EXPECT_LT(large, ReginaNative(native / 2));
            }

            EXPECT_NE(large, ReginaNative(native ^ Native(1)));
            if (native % 2 == 0)
                EXPECT_LT(large, ReginaNative(native ^ Native(1)));
            else
                EXPECT_GT(large, ReginaNative(native ^ Native(1)));

            EXPECT_NE(large, ReginaNative(native ^ firstBit));
            if (native >= 0)
                EXPECT_GT(large, ReginaNative(native ^ firstBit));
            else
                EXPECT_LT(large, ReginaNative(native ^ firstBit));

            if (native != 0 && native != firstBit) {
                EXPECT_NE(large, ReginaNative(-native));
                if (native > 0)
                    EXPECT_GT(large, ReginaNative(-native));
                else
                    EXPECT_LT(large, ReginaNative(-native));
            }
        }
    }
}

template <ArbitraryPrecisionInteger IntegerType, UnsignedCppInteger Native>
static void verifyCppIntegerType() {
    SCOPED_TRACE_TYPE(Native);

    using Limits = NativeUnsignedLimits<Native>;
    Limits::verify();

    verifyCppInteger<IntegerType, Native>(0);
    verifyCppInteger<IntegerType, Native>(1);
    verifyCppInteger<IntegerType, Native>(2);
    verifyCppInteger<IntegerType, Native>((Limits::max / 2) - 1);
    verifyCppInteger<IntegerType, Native>(Limits::max / 2);
    verifyCppInteger<IntegerType, Native>((Limits::max / 2) + 1);
    verifyCppInteger<IntegerType, Native>(Limits::max - 2);
    verifyCppInteger<IntegerType, Native>(Limits::max - 1);
    verifyCppInteger<IntegerType, Native>(Limits::max);

    if constexpr (sizeof(Native) > sizeof(int)) {
        Native sMax = INT_MAX;
        Native uMax = UINT_MAX;
        verifyCppInteger<IntegerType, Native>(sMax - 1);
        verifyCppInteger<IntegerType, Native>(sMax);
        verifyCppInteger<IntegerType, Native>(sMax + 1);
        verifyCppInteger<IntegerType, Native>(uMax - 1);
        verifyCppInteger<IntegerType, Native>(uMax);
        verifyCppInteger<IntegerType, Native>(uMax + 1);
    }
    if constexpr (sizeof(Native) > sizeof(long)) {
        Native sMax = LONG_MAX;
        Native uMax = ULONG_MAX;
        verifyCppInteger<IntegerType, Native>(sMax - 1);
        verifyCppInteger<IntegerType, Native>(sMax);
        verifyCppInteger<IntegerType, Native>(sMax + 1);
        verifyCppInteger<IntegerType, Native>(uMax - 1);
        verifyCppInteger<IntegerType, Native>(uMax);
        verifyCppInteger<IntegerType, Native>(uMax + 1);
    }
    if constexpr (sizeof(Native) > sizeof(long long)) {
        Native sMax = LLONG_MAX;
        Native uMax = ULLONG_MAX;
        verifyCppInteger<IntegerType, Native>(sMax - 1);
        verifyCppInteger<IntegerType, Native>(sMax);
        verifyCppInteger<IntegerType, Native>(sMax + 1);
        verifyCppInteger<IntegerType, Native>(uMax - 1);
        verifyCppInteger<IntegerType, Native>(uMax);
        verifyCppInteger<IntegerType, Native>(uMax + 1);
    }
}

template <ArbitraryPrecisionInteger IntegerType, SignedCppInteger Native>
static void verifyCppIntegerType() {
    SCOPED_TRACE_TYPE(Native);

    using Limits = NativeSignedLimits<Native>;
    Limits::verify();

    verifyCppInteger<IntegerType, Native>(Limits::min);
    verifyCppInteger<IntegerType, Native>(Limits::min + 1);
    verifyCppInteger<IntegerType, Native>(Limits::min + 2);
    verifyCppInteger<IntegerType, Native>((Limits::min / 2) - 1);
    verifyCppInteger<IntegerType, Native>(Limits::min / 2);
    verifyCppInteger<IntegerType, Native>((Limits::min / 2) + 1);
    verifyCppInteger<IntegerType, Native>(-2);
    verifyCppInteger<IntegerType, Native>(-1);
    verifyCppInteger<IntegerType, Native>(0);
    verifyCppInteger<IntegerType, Native>(1);
    verifyCppInteger<IntegerType, Native>(2);
    verifyCppInteger<IntegerType, Native>((Limits::max / 2) - 1);
    verifyCppInteger<IntegerType, Native>(Limits::max / 2);
    verifyCppInteger<IntegerType, Native>((Limits::max / 2) + 1);
    verifyCppInteger<IntegerType, Native>(Limits::max - 2);
    verifyCppInteger<IntegerType, Native>(Limits::max - 1);
    verifyCppInteger<IntegerType, Native>(Limits::max);

    if constexpr (sizeof(Native) > sizeof(int)) {
        Native sMin = INT_MIN;
        Native sMax = INT_MAX;
        Native uMax = UINT_MAX;
        verifyCppInteger<IntegerType, Native>(-uMax - 1);
        verifyCppInteger<IntegerType, Native>(-uMax);
        verifyCppInteger<IntegerType, Native>(-uMax + 1);
        verifyCppInteger<IntegerType, Native>(sMin - 1);
        verifyCppInteger<IntegerType, Native>(sMin);
        verifyCppInteger<IntegerType, Native>(sMin + 1);
        verifyCppInteger<IntegerType, Native>(sMax - 1);
        verifyCppInteger<IntegerType, Native>(sMax);
        verifyCppInteger<IntegerType, Native>(sMax + 1);
        verifyCppInteger<IntegerType, Native>(uMax - 1);
        verifyCppInteger<IntegerType, Native>(uMax);
        verifyCppInteger<IntegerType, Native>(uMax + 1);
    }
    if constexpr (sizeof(Native) > sizeof(long)) {
        Native sMin = LONG_MIN;
        Native sMax = LONG_MAX;
        Native uMax = ULONG_MAX;
        verifyCppInteger<IntegerType, Native>(-uMax - 1);
        verifyCppInteger<IntegerType, Native>(-uMax);
        verifyCppInteger<IntegerType, Native>(-uMax + 1);
        verifyCppInteger<IntegerType, Native>(sMin - 1);
        verifyCppInteger<IntegerType, Native>(sMin);
        verifyCppInteger<IntegerType, Native>(sMin + 1);
        verifyCppInteger<IntegerType, Native>(sMax - 1);
        verifyCppInteger<IntegerType, Native>(sMax);
        verifyCppInteger<IntegerType, Native>(sMax + 1);
        verifyCppInteger<IntegerType, Native>(uMax - 1);
        verifyCppInteger<IntegerType, Native>(uMax);
        verifyCppInteger<IntegerType, Native>(uMax + 1);
    }
    if constexpr (sizeof(Native) > sizeof(long long)) {
        Native sMin = LLONG_MIN;
        Native sMax = LLONG_MAX;
        Native uMax = ULLONG_MAX;
        verifyCppInteger<IntegerType, Native>(-uMax - 1);
        verifyCppInteger<IntegerType, Native>(-uMax);
        verifyCppInteger<IntegerType, Native>(-uMax + 1);
        verifyCppInteger<IntegerType, Native>(sMin - 1);
        verifyCppInteger<IntegerType, Native>(sMin);
        verifyCppInteger<IntegerType, Native>(sMin + 1);
        verifyCppInteger<IntegerType, Native>(sMax - 1);
        verifyCppInteger<IntegerType, Native>(sMax);
        verifyCppInteger<IntegerType, Native>(sMax + 1);
        verifyCppInteger<IntegerType, Native>(uMax - 1);
        verifyCppInteger<IntegerType, Native>(uMax);
        verifyCppInteger<IntegerType, Native>(uMax + 1);
    }
}

TYPED_TEST(IntegerTest, cppIntegerTypes) {
    verifyCppIntegerType<TypeParam, unsigned char>();
    verifyCppIntegerType<TypeParam, unsigned short>();
    verifyCppIntegerType<TypeParam, unsigned>();
    verifyCppIntegerType<TypeParam, unsigned long>();
    verifyCppIntegerType<TypeParam, unsigned long long>();
    verifyCppIntegerType<TypeParam, size_t>();

    verifyCppIntegerType<TypeParam, signed char>();
    verifyCppIntegerType<TypeParam, short>();
    verifyCppIntegerType<TypeParam, int>();
    verifyCppIntegerType<TypeParam, long>();
    verifyCppIntegerType<TypeParam, long long>();
    verifyCppIntegerType<TypeParam, ssize_t>();

#ifdef INT128_AVAILABLE
    verifyCppIntegerType<TypeParam, regina::UInt128>();
    verifyCppIntegerType<TypeParam, regina::Int128>();
#endif
}

template <SignedCppInteger Native>
static void verifyCppHelpers() {
    SCOPED_TRACE_TYPE(Native);

    using Limits = NativeSignedLimits<Native>;
    using UnsignedLimits = NativeUnsignedLimits<typename Limits::Unsigned>;

    EXPECT_EQ(regina::detail::negateToUnsignedType(Native(0)), 0);
    EXPECT_EQ(regina::detail::negateToUnsignedType(Native(-1)), 1);
    EXPECT_EQ(regina::detail::negateToUnsignedType(Native(-2)), 2);
    EXPECT_EQ(regina::detail::negateToUnsignedType(Native(Limits::min + 2)),
        static_cast<typename Limits::Unsigned>(Limits::max - 1));
    EXPECT_EQ(regina::detail::negateToUnsignedType(Native(Limits::min + 1)),
        static_cast<typename Limits::Unsigned>(Limits::max));
    EXPECT_EQ(regina::detail::negateToUnsignedType(Limits::min),
        UnsignedLimits::absMinSigned);

    EXPECT_EQ(regina::detail::differenceAsUnsigned(Limits::min, Limits::min),
        0);
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Limits::max, Limits::max),
        0);
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Native(Limits::min + 1),
        Limits::min), 1);
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Limits::max,
        Native(Limits::max - 1)), 1);
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Limits::max, Native(1)),
        UnsignedLimits::maxSigned - unsigned(1));
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Limits::max, Native(0)),
        UnsignedLimits::maxSigned);
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Limits::max, Native(-1)),
        UnsignedLimits::maxSigned + unsigned(1));
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Native(-1), Limits::min),
        UnsignedLimits::absMinSigned - unsigned(1));
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Native(0), Limits::min),
        UnsignedLimits::absMinSigned);
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Native(1), Limits::min),
        UnsignedLimits::absMinSigned + unsigned(1));
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Native(Limits::max - 1),
        Native(Limits::min + 1)), UnsignedLimits::max - unsigned(2));
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Native(Limits::max - 1),
        Limits::min), UnsignedLimits::max - unsigned(1));
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Limits::max,
        Native(Limits::min + 1)), UnsignedLimits::max - unsigned(1));
    EXPECT_EQ(regina::detail::differenceAsUnsigned(Limits::max, Limits::min),
        UnsignedLimits::max);
}

TYPED_TEST(IntegerTest, cppHelpers) {
    // These tests do not depend on TypeParam at all; however, the worst that
    // happens is that we run these tests twice.
    verifyCppHelpers<signed char>();
    verifyCppHelpers<short>();
    verifyCppHelpers<int>();
    verifyCppHelpers<long>();
    verifyCppHelpers<long long>();
    verifyCppHelpers<ssize_t>();
#ifdef INT128_AVAILABLE
    verifyCppHelpers<regina::Int128>();
#endif
}

template <ArbitraryPrecisionInteger IntegerType, CppInteger Native>
static void verifyCppIntegerPlusMinus(IntegerType lhs, Native rhs,
        std::optional<IntegerType> expected = std::nullopt) {
    IntegerType rhsAsRegina(rhs); // because we cannot print 128-bit ints
    SCOPED_TRACE_REGINA(lhs);
    SCOPED_TRACE_REGINA(rhsAsRegina);

    // Compute the sum using pure GMP arithmetic.
    IntegerType sum = gmpInteger(lhs) + gmpInteger(std::move(rhsAsRegina));
    SCOPED_TRACE_REGINA(sum);
    // We must not use rhsAsRegina again from here on.
    // Instead just use rhs, which is the native C++ integer.

    lhs.tryReduce();
    sum.tryReduce();
    if (expected)
        EXPECT_EQ(sum, *expected);

    {
        int leftSign = lhs.sign();
        if (leftSign > 0) EXPECT_LT(rhs, sum);
        else if (leftSign < 0) EXPECT_GT(rhs, sum);
        else EXPECT_EQ(rhs, sum);
    }
    if (lhs.isInfinite()) {
        EXPECT_TRUE(sum.isInfinite());
        EXPECT_EQ(lhs, sum);
    } else if constexpr (regina::SignedCppInteger<Native>) {
        EXPECT_FALSE(sum.isInfinite());
        if (rhs > 0) EXPECT_LT(lhs, sum);
        else if (rhs < 0) EXPECT_GT(lhs, sum);
        else EXPECT_EQ(lhs, sum);
    } else {
        EXPECT_FALSE(sum.isInfinite());
        if (rhs > 0) EXPECT_LT(lhs, sum);
        else EXPECT_EQ(lhs, sum);
    }

    {
        IntegerType x = lhs + rhs;
        EXPECT_EQ(x, sum);
        EXPECT_EQ(x.isNative(), lhs.isNative() && sum.isNative());
    }
    {
        IntegerType x = IntegerType(lhs) + rhs;
        EXPECT_EQ(x, sum);
        EXPECT_EQ(x.isNative(), lhs.isNative() && sum.isNative());
    }
    {
        IntegerType x = rhs + lhs;
        EXPECT_EQ(x, sum);
        EXPECT_EQ(x.isNative(), lhs.isNative() && sum.isNative());
    }
    {
        IntegerType x = rhs + IntegerType(lhs);
        EXPECT_EQ(x, sum);
        EXPECT_EQ(x.isNative(), lhs.isNative() && sum.isNative());
    }
    {
        IntegerType x = sum - rhs;
        EXPECT_EQ(x, lhs);
        EXPECT_EQ(x.isNative(), lhs.isNative() && sum.isNative());
    }
    {
        IntegerType x = IntegerType(sum) - rhs;
        EXPECT_EQ(x, lhs);
        EXPECT_EQ(x.isNative(), lhs.isNative() && sum.isNative());
    }
    {
        IntegerType x = lhs;
        x += rhs;
        EXPECT_EQ(x, sum);
        EXPECT_EQ(x.isNative(), lhs.isNative() && sum.isNative());
    }
    {
        IntegerType x = sum;
        x -= rhs;
        EXPECT_EQ(x, lhs);
        EXPECT_EQ(x.isNative(), lhs.isNative() && sum.isNative());
    }
}

template <ArbitraryPrecisionInteger IntegerType, SignedCppInteger Native>
static void verifyCppIntegerPlusMinus() {
    SCOPED_TRACE_TYPE(Native);

    using Limits = NativeSignedLimits<Native>;
    using UnsignedLimits = NativeUnsignedLimits<typename Limits::Unsigned>;
    Limits::verify();
    UnsignedLimits::verify();

    for (const auto& x : UnsignedLimits::template reginaCases<IntegerType>)
        for (auto y : Limits::nativeCases)
            verifyCppIntegerPlusMinus<IntegerType, Native>(x, y);


    if constexpr (sizeof(Native) >= sizeof(long)) {
        // Probe the boundaries between native vs large representation.
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            IntegerType(LONG_MIN) - 1, LONG_MIN, -IntegerType(ULONG_MAX) - 2);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, LONG_MIN, -IntegerType(ULONG_MAX) - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, LONG_MIN + 1, -IntegerType(ULONG_MAX));
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN + 1, LONG_MIN, -IntegerType(ULONG_MAX));
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, -1, -IntegerType((ULONG_MAX >> 1) + 2));
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            -1, LONG_MIN, -IntegerType((ULONG_MAX >> 1) + 2));
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            0, LONG_MIN, LONG_MIN);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, 0, LONG_MIN);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            1, LONG_MIN, LONG_MIN + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, 1, LONG_MIN + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN + 1, 0, LONG_MIN + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            0, LONG_MIN + 1, LONG_MIN + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, LONG_MAX, -1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, LONG_MIN, -1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN + 1, LONG_MAX, 0);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, LONG_MIN + 1, 0);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            -1, LONG_MAX, LONG_MAX - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, -1, LONG_MAX - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX - 1, 0, LONG_MAX - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            0, LONG_MAX - 1, LONG_MAX - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            0, LONG_MAX, LONG_MAX);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, 0, LONG_MAX);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, 1, (ULONG_MAX >> 1) + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            1, LONG_MAX, (ULONG_MAX >> 1) + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, LONG_MAX, ULONG_MAX - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            IntegerType(LONG_MAX) + 1, LONG_MAX, ULONG_MAX);
    }

    if constexpr (IntegerType::supportsInfinity) {
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            IntegerType::infinity, Limits::min, IntegerType::infinity);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            IntegerType::infinity, Limits::max, IntegerType::infinity);
    }
}

template <ArbitraryPrecisionInteger IntegerType, UnsignedCppInteger Native>
static void verifyCppIntegerPlusMinus() {
    SCOPED_TRACE_TYPE(Native);

    using Limits = NativeUnsignedLimits<Native>;
    using SignedLimits = NativeSignedLimits<typename Limits::Signed>;
    Limits::verify();
    SignedLimits::verify();

    for (const auto& x : Limits::template reginaCases<IntegerType>)
        for (auto y : Limits::nativeCases)
            verifyCppIntegerPlusMinus<IntegerType, Native>(x, y);

    if constexpr (sizeof(Native) >= sizeof(long)) {
        // Probe the boundaries between native vs large representation.
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, 0, LONG_MIN);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN + 1, 0, LONG_MIN + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, 1, LONG_MIN + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, LONG_MAX, -1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN + 1, LONG_MAX, 0);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, Native(LONG_MAX) + 1, 0);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN + 1, Native(LONG_MAX) + 1, 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            -1, LONG_MAX, LONG_MAX - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX - 1, 0, LONG_MAX - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            0, LONG_MAX, LONG_MAX);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, 0, LONG_MAX);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN, ULONG_MAX, LONG_MAX);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, 1, Native(LONG_MAX) + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            1, LONG_MAX, Native(LONG_MAX) + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            0, Native(LONG_MAX) + 1, Native(LONG_MAX) + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MIN + 1, ULONG_MAX, Native(LONG_MAX) + 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, LONG_MAX, ULONG_MAX - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            -1, ULONG_MAX, ULONG_MAX - 1);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            IntegerType(LONG_MAX) + 1, LONG_MAX, ULONG_MAX);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            LONG_MAX, Native(LONG_MAX) + 1, ULONG_MAX);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            IntegerType(LONG_MAX) + 1, Native(LONG_MAX) + 1,
            IntegerType(ULONG_MAX) + 1);
    }

    if constexpr (IntegerType::supportsInfinity) {
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            IntegerType::infinity, 0, IntegerType::infinity);
        verifyCppIntegerPlusMinus<IntegerType, Native>(
            IntegerType::infinity, Limits::max, IntegerType::infinity);
    }
}

TYPED_TEST(IntegerTest, cppIntegerPlusMinus) {
    verifyCppIntegerPlusMinus<TypeParam, unsigned char>();
    verifyCppIntegerPlusMinus<TypeParam, unsigned short>();
    verifyCppIntegerPlusMinus<TypeParam, unsigned>();
    verifyCppIntegerPlusMinus<TypeParam, unsigned long>();
    verifyCppIntegerPlusMinus<TypeParam, unsigned long long>();
    verifyCppIntegerPlusMinus<TypeParam, size_t>();

    verifyCppIntegerPlusMinus<TypeParam, signed char>();
    verifyCppIntegerPlusMinus<TypeParam, short>();
    verifyCppIntegerPlusMinus<TypeParam, int>();
    verifyCppIntegerPlusMinus<TypeParam, long>();
    verifyCppIntegerPlusMinus<TypeParam, long long>();
    verifyCppIntegerPlusMinus<TypeParam, ssize_t>();

#ifdef INT128_AVAILABLE
    verifyCppIntegerPlusMinus<TypeParam, regina::UInt128>();
    verifyCppIntegerPlusMinus<TypeParam, regina::Int128>();
#endif
}

template <ArbitraryPrecisionInteger IntegerType, CppInteger Native>
static void verifyCppIntegerMultiplyDivide(IntegerType lhs, Native rhs,
        std::optional<IntegerType> expected = std::nullopt) {
    IntegerType rhsAsRegina(rhs); // because we cannot print 128-bit ints
    SCOPED_TRACE_REGINA(lhs);
    SCOPED_TRACE_REGINA(rhsAsRegina);

    // Compute the product using pure GMP arithmetic.
    IntegerType product = gmpInteger(lhs) * gmpInteger(std::move(rhsAsRegina));
    SCOPED_TRACE_REGINA(product);
    // We must not use rhsAsRegina again from here on.
    // Instead just use rhs, which is the native C++ integer.

    lhs.tryReduce();
    product.tryReduce();
    if (expected)
        EXPECT_EQ(product, *expected);

    if (lhs.isInfinite()) {
        // Note: LargeInteger specifies that infinity * 0 == infinity.
        EXPECT_TRUE(product.isInfinite());
        EXPECT_EQ(lhs, product);
    } else if constexpr (regina::UnsignedCppInteger<Native>) {
        EXPECT_FALSE(product.isInfinite());
        EXPECT_EQ(product.sign(), rhs == 0 ? 0 : lhs.sign());
    } else {
        EXPECT_FALSE(product.isInfinite());
        EXPECT_EQ(product.sign(),
            rhs == 0 ? 0 : rhs > 0 ? lhs.sign() : -lhs.sign());
    }

    // The following tests identify not whether the result _could_ use a
    // native representation, but whether the Integer/LargeInteger algorithms
    // expect to actually _use_ one.
    //
    // For the following cases, the product algorithm detects overflows
    // precisely:
    // - (already using native rep) * (native representable)
    // - (already using native rep) * (any unsigned long)
    //
    bool productShouldBeNative = (lhs.isNative() && product.isNative());
    //
    // At this point, we have not considered at cases where (! lhs.isNative()).
    // Moreover, if sizeof(Native) > sizeof(long) then we have picked up some
    // additional cases that were not intended:
    // - 0 * (not native representable), where the algorithm uses a native 0;
    // - (-1) * |LONG_MIN|, where the algorithm uses a GMP representation.
    // We handle these extra cases in the subsequent tests below.
    //
    if constexpr (sizeof(Native) <= sizeof(long)) {
        // In this case, even if (! lhs.isNative()), the algorithm still
        // optimises to use a native representation for the case rhs == 0.
        productShouldBeNative |= (rhs == 0 && ! lhs.isInfinite());
    } else {
        productShouldBeNative |= lhs.isZero();
        productShouldBeNative &= ! (lhs == -1 && product == LONG_MIN);
    }

    {
        IntegerType x = lhs * rhs;
        EXPECT_EQ(x, product);
        EXPECT_EQ(x.isNative(), productShouldBeNative);
    }
    {
        IntegerType x = IntegerType(lhs) * rhs;
        EXPECT_EQ(x, product);
        EXPECT_EQ(x.isNative(), productShouldBeNative);
    }
    {
        IntegerType x = rhs * lhs;
        EXPECT_EQ(x, product);
        EXPECT_EQ(x.isNative(), productShouldBeNative);
    }
    {
        IntegerType x = rhs * IntegerType(lhs);
        EXPECT_EQ(x, product);
        EXPECT_EQ(x.isNative(), productShouldBeNative);
    }
    {
        IntegerType x = lhs;
        x *= rhs;
        EXPECT_EQ(x, product);
        EXPECT_EQ(x.isNative(), productShouldBeNative);
    }

    if (rhs != 0 && ! lhs.isInfinite()) {
        // Opportunistically use this product as a test for exact division.
        bool quotientShouldBeNative = product.isNative() &&
            ! (product == LONG_MIN && rhs == -1);

        {
            IntegerType x = product.divExact(rhs);
            EXPECT_EQ(x, lhs);
            EXPECT_EQ(x.isNative(), quotientShouldBeNative);
        }
        {
            IntegerType x = IntegerType(product).divExact(rhs);
            EXPECT_EQ(x, lhs);
            EXPECT_EQ(x.isNative(), quotientShouldBeNative);
        }
        {
            IntegerType x = product;
            EXPECT_EQ(x.divByExact(rhs), lhs);
            EXPECT_EQ(x.isNative(), quotientShouldBeNative);
        }
    }
}

template <ArbitraryPrecisionInteger IntegerType, SignedCppInteger Native>
static void verifyCppIntegerMultiplyDivide() {
    SCOPED_TRACE_TYPE(Native);

    using Limits = NativeSignedLimits<Native>;
    using Unsigned = typename Limits::Unsigned;
    using UnsignedLimits = NativeUnsignedLimits<Unsigned>;
    Limits::verify();
    UnsignedLimits::verify();

    for (const auto& x : UnsignedLimits::template reginaCases<IntegerType>) {
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, -2, -x - x);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, -1, -x);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, 0, 0);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, 1, x);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, 2, x + x);

        for (auto y : Limits::nativeCases)
            verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, y);
    }

    if constexpr (sizeof(Native) >= sizeof(long)) {
        // Probe the boundaries between native vs large representation.
        static constexpr Native rootBit = (Native(1) << (4 * sizeof(long)));

        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN, 2, -IntegerType(ULONG_MAX) - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, LONG_MIN, -IntegerType(ULONG_MAX) - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            Unsigned(LONG_MAX) + 1, -2, -IntegerType(ULONG_MAX) - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN + 1, 2, -IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, LONG_MIN + 1, -IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MAX, -2, -IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, LONG_MAX, -IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -(rootBit + 1), rootBit / 2, IntegerType(LONG_MIN) - (rootBit / 2));
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit + 1, -rootBit / 2, IntegerType(LONG_MIN) - (rootBit / 2));
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -(rootBit / 2), rootBit + 1, IntegerType(LONG_MIN) - (rootBit / 2));
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit / 2, -(rootBit + 1), IntegerType(LONG_MIN) - (rootBit / 2));
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -(rootBit), (rootBit / 2) + 1, IntegerType(LONG_MIN) - rootBit);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, -((rootBit / 2) + 1), IntegerType(LONG_MIN) - rootBit);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -((rootBit / 2) + 1), rootBit, IntegerType(LONG_MIN) - rootBit);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            (rootBit / 2) + 1, -rootBit, IntegerType(LONG_MIN) - rootBit);

        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            (LONG_MIN / 2) - 1, 2, IntegerType(LONG_MIN) - 2);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, (LONG_MIN / 2) - 1, IntegerType(LONG_MIN) - 2);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            (LONG_MAX / 2) + 2, -2, IntegerType(LONG_MIN) - 2);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, (LONG_MAX / 2) + 2, IntegerType(LONG_MIN) - 2);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN / 2, 2, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, LONG_MIN / 2, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            (LONG_MAX / 2) + 1, -2, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, (LONG_MAX / 2) + 1, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            Unsigned(LONG_MAX) + 1, -1, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            1, LONG_MIN, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -rootBit, rootBit / 2, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, -(rootBit / 2), LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -(rootBit / 2), rootBit, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit / 2, -rootBit, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -1, LONG_MAX, LONG_MIN + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, (rootBit / 2) - 1, LONG_MAX - rootBit + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -rootBit, -(rootBit / 2) + 1, LONG_MAX - rootBit + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            (rootBit / 2) - 1, rootBit, LONG_MAX - rootBit + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -(rootBit / 2) + 1, -rootBit, LONG_MAX - rootBit + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit - 1, rootBit / 2, LONG_MAX - (rootBit / 2) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -rootBit + 1, -rootBit / 2, LONG_MAX - (rootBit / 2) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit / 2, rootBit - 1, LONG_MAX - (rootBit / 2) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -rootBit / 2, -rootBit + 1, LONG_MAX - (rootBit / 2) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MAX / 2, 2, LONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN / 2 + 1, -2, LONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, LONG_MAX / 2, LONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, LONG_MIN / 2 + 1, LONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            1, LONG_MAX, LONG_MAX);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -1, LONG_MIN + 1, LONG_MAX);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MAX / 2 + 1, 2, Unsigned(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN / 2, -2, Unsigned(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, LONG_MAX / 2 + 1, Unsigned(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, LONG_MIN / 2, Unsigned(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, rootBit / 2, Unsigned(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -rootBit, -rootBit / 2, Unsigned(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit / 2, rootBit, Unsigned(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -rootBit / 2, -rootBit, Unsigned(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -1, LONG_MIN, Unsigned(LONG_MAX)+ 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, rootBit - 1, ULONG_MAX - Unsigned(rootBit) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -rootBit, -rootBit + 1, ULONG_MAX - Unsigned(rootBit) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit - 1, rootBit, ULONG_MAX - Unsigned(rootBit) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -rootBit + 1, -rootBit, ULONG_MAX - Unsigned(rootBit) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MAX, 2, ULONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN + 1, -2, ULONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, LONG_MAX, ULONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, LONG_MIN + 1, ULONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -IntegerType(ULONG_MAX), -1, ULONG_MAX);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            Unsigned(LONG_MAX) + 1, 2, IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN, -2, IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, LONG_MIN, IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, rootBit, IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -rootBit, -rootBit, IntegerType(ULONG_MAX) + 1);
    }

    if constexpr (IntegerType::supportsInfinity) {
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            IntegerType::infinity, Limits::min, IntegerType::infinity);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            IntegerType::infinity, Limits::max, IntegerType::infinity);
    }
}

template <ArbitraryPrecisionInteger IntegerType, UnsignedCppInteger Native>
static void verifyCppIntegerMultiplyDivide() {
    SCOPED_TRACE_TYPE(Native);

    using Limits = NativeUnsignedLimits<Native>;
    using Signed = typename Limits::Signed;
    using SignedLimits = NativeSignedLimits<Signed>;
    Limits::verify();
    SignedLimits::verify();

    for (const auto& x : Limits::template reginaCases<IntegerType>) {
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, 0, 0);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, 1, x);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, 2, x + x);

        for (auto y : Limits::nativeCases)
            verifyCppIntegerMultiplyDivide<IntegerType, Native>(x, y);
    }

    if constexpr (sizeof(Native) >= sizeof(long)) {
        // Probe the boundaries between native vs large representation.
        static constexpr Native rootBit = (Native(1) << (4 * sizeof(long)));

        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN, 2, -IntegerType(ULONG_MAX) - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, Native(LONG_MAX) + 1, -IntegerType(ULONG_MAX) - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN + 1, 2, -IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, LONG_MAX, -IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -Signed(rootBit + 1), rootBit / 2,
                IntegerType(LONG_MIN) - (rootBit / 2));
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -Signed(rootBit / 2), rootBit + 1,
                IntegerType(LONG_MIN) - (rootBit / 2));
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -Signed(rootBit), (rootBit / 2) + 1,
                IntegerType(LONG_MIN) - rootBit);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -Signed((rootBit / 2) + 1), rootBit,
                IntegerType(LONG_MIN) - rootBit);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            (LONG_MIN / 2) - 1, 2, IntegerType(LONG_MIN) - 2);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, (LONG_MAX / 2) + 2, IntegerType(LONG_MIN) - 2);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MIN / 2, 2, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -2, (LONG_MAX / 2) + 1, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -1, Native(LONG_MAX) + 1, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -Signed(rootBit), rootBit / 2, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            -Signed(rootBit / 2), rootBit, LONG_MIN);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, (rootBit / 2) - 1, LONG_MAX - rootBit + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            (rootBit / 2) - 1, rootBit, LONG_MAX - rootBit + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit - 1, rootBit / 2, LONG_MAX - (rootBit / 2) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit / 2, rootBit - 1, LONG_MAX - (rootBit / 2) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MAX / 2, 2, LONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, LONG_MAX / 2, LONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            1, LONG_MAX, LONG_MAX);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            LONG_MAX / 2 + 1, 2, Native(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, LONG_MAX / 2 + 1, Native(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, rootBit / 2, Native(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit / 2, rootBit, Native(LONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, rootBit - 1, ULONG_MAX - rootBit + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit - 1, rootBit, ULONG_MAX - rootBit + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            ULONG_MAX / 2, 2, ULONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, ULONG_MAX / 2, ULONG_MAX - 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            1, ULONG_MAX, ULONG_MAX);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            ULONG_MAX / 2 + 1, 2, IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            2, ULONG_MAX / 2 + 1, IntegerType(ULONG_MAX) + 1);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            rootBit, rootBit, IntegerType(ULONG_MAX) + 1);
    }

    if constexpr (IntegerType::supportsInfinity) {
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            IntegerType::infinity, 0, IntegerType::infinity);
        verifyCppIntegerMultiplyDivide<IntegerType, Native>(
            IntegerType::infinity, Limits::max, IntegerType::infinity);
    }
}

TYPED_TEST(IntegerTest, cppIntegerMultiplyDivide) {
    verifyCppIntegerMultiplyDivide<TypeParam, unsigned char>();
    verifyCppIntegerMultiplyDivide<TypeParam, unsigned short>();
    verifyCppIntegerMultiplyDivide<TypeParam, unsigned>();
    verifyCppIntegerMultiplyDivide<TypeParam, unsigned long>();
    verifyCppIntegerMultiplyDivide<TypeParam, unsigned long long>();
    verifyCppIntegerMultiplyDivide<TypeParam, size_t>();

    verifyCppIntegerMultiplyDivide<TypeParam, signed char>();
    verifyCppIntegerMultiplyDivide<TypeParam, short>();
    verifyCppIntegerMultiplyDivide<TypeParam, int>();
    verifyCppIntegerMultiplyDivide<TypeParam, long>();
    verifyCppIntegerMultiplyDivide<TypeParam, long long>();
    verifyCppIntegerMultiplyDivide<TypeParam, ssize_t>();

#ifdef INT128_AVAILABLE
    verifyCppIntegerMultiplyDivide<TypeParam, regina::UInt128>();
    verifyCppIntegerMultiplyDivide<TypeParam, regina::Int128>();
#endif
}

template <ArbitraryPrecisionInteger IntegerType, CppInteger Native>
static void verifyCppIntegerDivMod(IntegerType lhs, Native rhs) {
    // We don't need to pass expected values here, because correctness can be
    // certified via +, *, and the definitions of div/mod.
    SCOPED_TRACE_REGINA(lhs);
    SCOPED_TRACE_REGINA(IntegerType(rhs)); // to support 128-bit ints

    if (lhs.isInfinite()) {
        verifyInfinite(lhs / rhs);
        verifyInfinite(IntegerType(lhs) / rhs);
        {
            IntegerType q = lhs;
            verifyInfinite(q /= rhs);
        }

        if (rhs == 0) {
            EXPECT_THROW({ lhs % rhs; }, regina::DivisionByZero);
            EXPECT_THROW({ IntegerType(lhs) % rhs; }, regina::DivisionByZero);
            {
                IntegerType q = lhs;
                EXPECT_THROW({ q %= rhs; }, regina::DivisionByZero);
            }
        } else {
            EXPECT_EQ(lhs % rhs, 0);
            EXPECT_EQ(IntegerType(lhs) % rhs, 0);
            {
                IntegerType q = lhs;
                EXPECT_EQ(q %= rhs, 0);
            }
        }

        // We cannot test divExact() / divByExact() when lhs is infinite.
        return;
    }

    if (rhs == 0) {
        if constexpr (IntegerType::supportsInfinity) {
            verifyInfinite(lhs / rhs);
            verifyInfinite(IntegerType(lhs) / rhs);
            {
                IntegerType q = lhs;
                verifyInfinite(q /= rhs);
            }
        } else {
            EXPECT_THROW({ lhs / rhs; }, regina::DivisionByZero);
            EXPECT_THROW({ IntegerType(lhs) / rhs; }, regina::DivisionByZero);
            {
                IntegerType q = lhs;
                EXPECT_THROW({ q /= rhs; }, regina::DivisionByZero);
            }
        }

        EXPECT_THROW({ lhs % rhs; }, regina::DivisionByZero);
        EXPECT_THROW({ IntegerType(lhs) % rhs; }, regina::DivisionByZero);
        {
            IntegerType q = lhs;
            EXPECT_THROW({ q %= rhs; }, regina::DivisionByZero);
        }

        // We cannot test divExact() / divByExact() when lhs is infinite.
        return;
    }

    // From here on: lhs is finite, and rhs ≠ 0.

    lhs.tryReduce();

    // Division should round towards zero, and mod (when non-zero) should take
    // the sign of lhs.  Note: |rhs| might not fit into Native, and for an
    // unsigned native type, -|rhs| definitely might not fit into Native.
    // TODO: Check nativeness of results
    int lhsSign = lhs.sign();
    IntegerType rhsAbs = IntegerType(rhs).abs();

    const IntegerType q = lhs / rhs;
    const IntegerType r = lhs % rhs;

    if (lhsSign > 0) {
        EXPECT_GE(r, 0);
        EXPECT_LT(r, rhsAbs);
    } else if (lhsSign < 0) {
        EXPECT_LE(r, 0);
        EXPECT_GT(r, -rhsAbs);
    } else {
        EXPECT_EQ(q, 0);
        EXPECT_EQ(r, 0);
    }

    SCOPED_TRACE_REGINA(q);
    SCOPED_TRACE_REGINA(r);
    EXPECT_EQ(q * rhs + r, lhs);

    EXPECT_EQ(IntegerType(lhs) / rhs, q);
    EXPECT_EQ(IntegerType(lhs) % rhs, r);
    {
        IntegerType tmp = lhs;
        EXPECT_EQ(tmp /= rhs, q);
    }
    {
        IntegerType tmp = lhs;
        EXPECT_EQ(tmp %= rhs, r);
    }

    const IntegerType product = lhs - r;
    EXPECT_EQ(product.divExact(rhs), q);
    EXPECT_EQ(IntegerType(product).divExact(rhs), q);
    {
        IntegerType tmp = product;
        EXPECT_EQ(tmp.divByExact(rhs), q);
    }
}

template <ArbitraryPrecisionInteger IntegerType, CppInteger Native>
static void verifyCppIntegerDivMod() {
    SCOPED_TRACE_TYPE(Native);

    using I = IntegerType;

    if constexpr (SignedCppInteger<Native>) {
        using Limits = NativeSignedLimits<Native>;
        using Unsigned = typename Limits::Unsigned;
        using UnsignedLimits = NativeUnsignedLimits<Unsigned>;
        Limits::verify();
        UnsignedLimits::verify();

        for (const auto& x : UnsignedLimits::template reginaCases<IntegerType>)
            for (auto y : Limits::nativeCases)
                verifyCppIntegerDivMod<I, Native>(x, y);

        if constexpr (IntegerType::supportsInfinity) {
            verifyCppIntegerDivMod<I, Native>(I::infinity, Limits::min);
            verifyCppIntegerDivMod<I, Native>(I::infinity, Limits::max);
        }
    } else {
        using Limits = NativeUnsignedLimits<Native>;
        using Signed = typename Limits::Signed;
        using SignedLimits = NativeSignedLimits<Signed>;
        Limits::verify();
        SignedLimits::verify();

        for (const auto& x : Limits::template reginaCases<IntegerType>)
            for (auto y : Limits::nativeCases)
                verifyCppIntegerDivMod<I, Native>(x, y);

        if constexpr (IntegerType::supportsInfinity) {
            verifyCppIntegerDivMod<I, Native>(I::infinity, 0);
            verifyCppIntegerDivMod<I, Native>(I::infinity, Limits::max);
        }
    }

    // Probe the boundaries between native vs large representation.
    std::vector<Native> divisors { 1, 2, 3 };
    // Make sure we got the initializer_list constructor just now:
    ASSERT_EQ(divisors.size(), 3);
    if constexpr (SignedCppInteger<Native>) {
        divisors.insert(divisors.end(), { -1, -2, -3 });
    }

    if constexpr (sizeof(Native) >= sizeof(long)) {
        static constexpr long halfLong = (LONG_MAX >> 1) + 1; // of the form 2^k

        divisors.insert(divisors.end(), { halfLong - 1, halfLong, halfLong + 1,
            LONG_MAX - 1, LONG_MAX });
        if constexpr (SignedCppInteger<Native>)
            divisors.insert(divisors.end(), { LONG_MIN, LONG_MIN + 1,
                -halfLong - 1, -halfLong, -halfLong + 1 });
    }

    for (Native n : divisors) {
        verifyCppIntegerDivMod<I, Native>(I(LONG_MIN) - 1, n);
        verifyCppIntegerDivMod<I, Native>(LONG_MIN, n);
        verifyCppIntegerDivMod<I, Native>(LONG_MIN + 1, n);
        verifyCppIntegerDivMod<I, Native>(LONG_MAX - 1, n);
        verifyCppIntegerDivMod<I, Native>(LONG_MAX, n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MAX) + 1, n);

        verifyCppIntegerDivMod<I, Native>(I(LONG_MIN) * n - n, n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MIN) * n - (n - 1), n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MIN) * n - 1, n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MIN) * n, n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MIN) * n + 1, n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MIN) * n + (n - 1), n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MIN) * n + n, n);

        verifyCppIntegerDivMod<I, Native>(I(LONG_MAX) * n - n, n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MAX) * n - (n - 1), n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MAX) * n - 1, n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MAX) * n, n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MAX) * n + 1, n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MAX) * n + (n - 1), n);
        verifyCppIntegerDivMod<I, Native>(I(LONG_MAX) * n + n, n);
    }
}

TYPED_TEST(IntegerTest, cppIntegerDivMod) {
    verifyCppIntegerDivMod<TypeParam, unsigned char>();
    verifyCppIntegerDivMod<TypeParam, unsigned short>();
    verifyCppIntegerDivMod<TypeParam, unsigned>();
    verifyCppIntegerDivMod<TypeParam, unsigned long>();
    verifyCppIntegerDivMod<TypeParam, unsigned long long>();
    verifyCppIntegerDivMod<TypeParam, size_t>();

    verifyCppIntegerDivMod<TypeParam, signed char>();
    verifyCppIntegerDivMod<TypeParam, short>();
    verifyCppIntegerDivMod<TypeParam, int>();
    verifyCppIntegerDivMod<TypeParam, long>();
    verifyCppIntegerDivMod<TypeParam, long long>();
    verifyCppIntegerDivMod<TypeParam, ssize_t>();

#ifdef INT128_AVAILABLE
    verifyCppIntegerDivMod<TypeParam, regina::UInt128>();
    verifyCppIntegerDivMod<TypeParam, regina::Int128>();
#endif
}

template <ArbitraryPrecisionInteger IntegerType, CppInteger Native>
static void verifySafeValueSuccess(IntegerType value, Native expected) {
    SCOPED_TRACE_REGINA(value);

    {
        Native computed;
        EXPECT_NO_THROW({ computed = value.template safeValue<Native>(); });
        EXPECT_EQ(computed, expected);
        EXPECT_EQ(value.template unsafeValue<Native>(), expected);
    }

    if (value.isNative()) {
        value.makeLarge();
        EXPECT_FALSE(value.isNative());
    } else {
        value.tryReduce(); // might or might not be possible
    }

    {
        Native computed;
        EXPECT_NO_THROW({ computed = value.template safeValue<Native>(); });
        EXPECT_EQ(computed, expected);
        EXPECT_EQ(value.template unsafeValue<Native>(), expected);
    }
}

template <ArbitraryPrecisionInteger IntegerType, CppInteger Native>
static void verifySafeValueFailure(IntegerType value) {
    SCOPED_TRACE_REGINA(value);

    EXPECT_THROW({ value.template safeValue<Native>(); },
        regina::IntegerOverflow);

    if (value.isNative()) {
        value.makeLarge();
        EXPECT_FALSE(value.isNative());
    } else {
        value.tryReduce(); // might or might not be possible
    }

    EXPECT_THROW({ value.template safeValue<Native>(); },
        regina::IntegerOverflow);
}

template <ArbitraryPrecisionInteger IntegerType, UnsignedCppInteger Native>
static void verifySafeValue() {
    SCOPED_TRACE_TYPE(Native);

    using Limits = NativeUnsignedLimits<Native>;
    Limits::verify();

    // Compute the same value directly in Regina's large integer type.
    IntegerType maxRegina = Limits::template maxAs<IntegerType>();
    EXPECT_EQ(maxRegina, Limits::max);

    verifySafeValueFailure<IntegerType, Native>(-maxRegina - 1);
    verifySafeValueFailure<IntegerType, Native>(-maxRegina);
    verifySafeValueFailure<IntegerType, Native>(-maxRegina + 1);
    verifySafeValueFailure<IntegerType, Native>(-(maxRegina / 2) - 1);
    verifySafeValueFailure<IntegerType, Native>(-(maxRegina / 2));
    verifySafeValueFailure<IntegerType, Native>(-(maxRegina / 2) + 1);
    verifySafeValueFailure<IntegerType, Native>(-1);
    verifySafeValueSuccess<IntegerType, Native>(0, 0);
    verifySafeValueSuccess<IntegerType, Native>(1, 1);
    verifySafeValueSuccess<IntegerType, Native>((maxRegina / 2) - 1,
        (Limits::max / 2) - 1);
    verifySafeValueSuccess<IntegerType, Native>(maxRegina / 2, Limits::max / 2);
    verifySafeValueSuccess<IntegerType, Native>((maxRegina / 2) + 1,
        (Limits::max / 2) + 1);
    verifySafeValueSuccess<IntegerType, Native>(maxRegina - 2, Limits::max - 2);
    verifySafeValueSuccess<IntegerType, Native>(maxRegina - 1, Limits::max - 1);
    verifySafeValueSuccess<IntegerType, Native>(maxRegina, Limits::max);
    verifySafeValueFailure<IntegerType, Native>(maxRegina + 1);
    verifySafeValueFailure<IntegerType, Native>(maxRegina + 2);
    verifySafeValueFailure<IntegerType, Native>(maxRegina * 2);
}

template <ArbitraryPrecisionInteger IntegerType, SignedCppInteger Native>
static void verifySafeValue() {
    SCOPED_TRACE_TYPE(Native);

    using Limits = NativeSignedLimits<Native>;
    Limits::verify();

    // Compute the same values directly in Regina's large integer type.
    // They should be (-100...0) and (+11...1) in binary.
    IntegerType minRegina = Limits::template minAs<IntegerType>();
    IntegerType maxRegina = Limits::template maxAs<IntegerType>();
    EXPECT_EQ(minRegina, Limits::min);
    EXPECT_EQ(maxRegina, Limits::max);

    verifySafeValueFailure<IntegerType, Native>(minRegina * 2);
    verifySafeValueFailure<IntegerType, Native>(minRegina - 2);
    verifySafeValueFailure<IntegerType, Native>(minRegina - 1);
    verifySafeValueSuccess<IntegerType, Native>(minRegina, Limits::min);
    verifySafeValueSuccess<IntegerType, Native>(minRegina + 1, Limits::min + 1);
    verifySafeValueSuccess<IntegerType, Native>(minRegina + 2, Limits::min + 2);
    verifySafeValueSuccess<IntegerType, Native>((minRegina / 2) - 1,
        (Limits::min / 2) - 1);
    verifySafeValueSuccess<IntegerType, Native>(minRegina / 2, Limits::min / 2);
    verifySafeValueSuccess<IntegerType, Native>((minRegina / 2) + 1,
        (Limits::min / 2) + 1);
    verifySafeValueSuccess<IntegerType, Native>(-1, -1);
    verifySafeValueSuccess<IntegerType, Native>(0, 0);
    verifySafeValueSuccess<IntegerType, Native>(1, 1);
    verifySafeValueSuccess<IntegerType, Native>((maxRegina / 2) - 1,
        (Limits::max / 2) - 1);
    verifySafeValueSuccess<IntegerType, Native>(maxRegina / 2, Limits::max / 2);
    verifySafeValueSuccess<IntegerType, Native>((maxRegina / 2) + 1,
        (Limits::max / 2) + 1);
    verifySafeValueSuccess<IntegerType, Native>(maxRegina - 2, Limits::max - 2);
    verifySafeValueSuccess<IntegerType, Native>(maxRegina - 1, Limits::max - 1);
    verifySafeValueSuccess<IntegerType, Native>(maxRegina, Limits::max);
    verifySafeValueFailure<IntegerType, Native>(maxRegina + 1);
    verifySafeValueFailure<IntegerType, Native>(maxRegina + 2);
    verifySafeValueFailure<IntegerType, Native>(maxRegina * 2);

    if constexpr (IntegerType::supportsInfinity)
        verifySafeValueFailure<IntegerType, Native>(IntegerType::infinity);
}

TYPED_TEST(IntegerTest, safeValue) {
    verifySafeValue<TypeParam, unsigned char>();
    verifySafeValue<TypeParam, unsigned short>();
    verifySafeValue<TypeParam, unsigned>();
    verifySafeValue<TypeParam, unsigned long>();
    verifySafeValue<TypeParam, unsigned long long>();
    verifySafeValue<TypeParam, size_t>();

    verifySafeValue<TypeParam, signed char>();
    verifySafeValue<TypeParam, short>();
    verifySafeValue<TypeParam, int>();
    verifySafeValue<TypeParam, long>();
    verifySafeValue<TypeParam, long long>();
    verifySafeValue<TypeParam, ssize_t>();

#ifdef INT128_AVAILABLE
    verifySafeValue<TypeParam, regina::UInt128>();
    verifySafeValue<TypeParam, regina::Int128>();
#endif
}

