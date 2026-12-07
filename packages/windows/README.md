# Install with Wix

Install the wix software and install the extension:

```
wix extension add WixToolset.UI.wixext
```

Verify the version installed and recopy it in *buildmsi.bat*.

Copy the cameo-server.jar, cameo-console.jar and cameo-file-transfer.jar files in the current directory.
Compile msi:

```
buildmsi.bat
```

Debug the installation with log:

```
msiexec /i cameo.msi /l* cameo.log
```
