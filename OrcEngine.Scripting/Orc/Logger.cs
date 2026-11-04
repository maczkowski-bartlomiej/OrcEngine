using System.Diagnostics.CodeAnalysis;
using System.Runtime.CompilerServices;
using Orc.Internal;

namespace Orc;

public static class Logger
{
	public static void Info(
		string message,
		[CallerFilePath] string file = "",
		[CallerLineNumber] int line = 0,
		[CallerMemberName] string member = "")
	{
		NativeBindings.Log(2, file, line, member, message);
	}

	public static void Warning(
		string message,
		[CallerFilePath] string file = "",
		[CallerLineNumber] int line = 0,
		[CallerMemberName] string member = "")
	{
		NativeBindings.Log(3, file, line, member, message);
	}

	[DoesNotReturn]
	public static void Fatal(
		string message,
		[CallerFilePath] string file = "",
		[CallerLineNumber] int line = 0,
		[CallerMemberName] string member = "")
	{
		NativeBindings.Log(5, file, line, member, message);
		NativeBindings.Fatal(message);
	}
}
