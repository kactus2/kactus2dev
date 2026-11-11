//-----------------------------------------------------------------------------
// File: SystemVerilogSyntax.h
//-----------------------------------------------------------------------------
// Project: Kactus2
// Author: Esko Pekkarinen
// Date: 11.12.2014
//
// Description:
// Common elements of SystemVerilog.
//-----------------------------------------------------------------------------

#include <QString>

namespace SystemVerilogSyntax
{
    // The number of digits in a literal is not limited here. Literals that do not fit in 64 bits are
    // rejected when their value is evaluated in SystemVerilogExpressionParser::parseConstant().
    const QString SIZE = QStringLiteral("[1-9]?[0-9]*");
    const QString SIGNED = QStringLiteral("[sS]?");

    const QString BOOLEAN_VALUE = QStringLiteral("(?i)true|(?i)false");
    const QString REAL_NUMBER = QStringLiteral("[-+]?[0-9_]+[.][0-9_]+");
    const QString DECIMAL_NUMBER = QStringLiteral("(?:") + SIZE + QStringLiteral("'") + SIGNED + QStringLiteral("[dD]?)?[0-9_]+");
    const QString HEXADECIMAL_NUMBER = SIZE + QStringLiteral("'") + SIGNED + QStringLiteral("[hH][0-9a-fA-F_]+");
    const QString OCTAL_NUMBER = SIZE + QStringLiteral("'") + SIGNED + QStringLiteral("[oO][0-7_]+");
    const QString BINARY_NUMBER = SIZE + QStringLiteral("'") + SIGNED + QStringLiteral("[bB][01_]+");

    const QString INTEGRAL_NUMBER = QStringLiteral("[+-]?(?:") + HEXADECIMAL_NUMBER + QStringLiteral("|") +
        OCTAL_NUMBER + QStringLiteral("|") + BINARY_NUMBER + QStringLiteral("|") + DECIMAL_NUMBER + QStringLiteral(")");

    const QString STRING_LITERAL = QStringLiteral("\"[^\"]*\"");

    inline const QString MATH_FUNCTION = QStringLiteral("[$]pow|[$]clog2|[$]exp|[$]sqrt");
}
