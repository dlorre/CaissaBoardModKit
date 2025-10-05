IMPLEMENTATION

If you wish to use a similar method for your game, feel free to use the Plugin and the subsystems I provide here.

The references are given in the [CREDITS](CREDITS.md)

This mod kit only creates the pak files, for the unpacking the method is rather straightforward, with 2 issues:

1) The modkit project must have the same name as the real game.

2) If you use IoStore it must be activated on both side, but then you will encounter an issue with GetPakContent 

This is because you won't be able to list the contents from the .pak but need to provide .ucas or the .utoc instead:


    TArray<FString> UBFL_Pak::GetPakContent(const FString& PakFilePath, bool bOnlyCooked /*= true*/)
    {
    TArray<FString> PakContent;
    
    FString UtocPath = FPaths::ChangeExtension(PakFilePath, TEXT("ucas"));
    ...
    }

is an easy way to fix it.