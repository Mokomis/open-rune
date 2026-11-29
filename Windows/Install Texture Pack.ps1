param(
    [string]$PackDirectory=$PSScriptRoot,
    [string]$GameDirectory=(Join-Path $env:LOCALAPPDATA 'OpenRune/game')
)
$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$packFiles=@(Get-ChildItem -LiteralPath $PackDirectory -Filter 'open-rune-*-textures-windows-*.zip' -File | Sort-Object Name)
if($packFiles.Count -lt 1 -or $packFiles.Count -gt 64){throw 'Put all Windows texture ZIP parts together in one folder.'}
if(!(Test-Path (Join-Path $GameDirectory 'System/RuneI.u') -PathType Leaf)){throw 'Import your Rune Classic game files in Open Rune first.'}
$parent=Join-Path $GameDirectory 'TexturePacks'
$destination=Join-Path $parent 'OpenRune-release'
if(Test-Path $destination){throw 'The release texture pack is already installed.'}
$stage=Join-Path $parent ('.release-import-'+[Guid]::NewGuid().ToString('N'))
[IO.Directory]::CreateDirectory($stage) | Out-Null
$numbers=[Collections.Generic.HashSet[int]]::new()
$packId=''
try {
    foreach($file in $packFiles) {
        $zip=[IO.Compression.ZipFile]::OpenRead($file.FullName)
        try {
            $header=$zip.GetEntry('pack-part.json')
            if($null -eq $header -or $header.Length -gt 2MB){throw 'Invalid texture pack manifest.'}
            $reader=[IO.StreamReader]::new($header.Open())
            try{$part=ConvertFrom-Json ($reader.ReadToEnd())}finally{$reader.Dispose()}
            if($part.version -ne 1 -or $part.platform -ne 'windows' -or $part.parts -ne $packFiles.Count -or
                $part.pack -cnotmatch '^[0-9a-f]{64}$' -or ($packId -and $packId -cne $part.pack) -or
                $part.part -lt 1 -or $part.part -gt $part.parts -or !$numbers.Add([int]$part.part)) {
                throw 'Select all ZIP parts from one Windows texture pack.'
            }
            $packId=$part.pack
            $files=$part.files.PSObject.Properties
            if(@($files).Count -ne ($zip.Entries.Count-1)){throw 'Invalid texture file list.'}
            Write-Host "Installing texture part $($part.part) of $($part.parts)"
            $volumeBytes=0L
            foreach($entry in $zip.Entries) {
                $name=$entry.FullName
                if($name -ceq 'pack-part.json'){continue}
                if($name -cne 'index.tsv' -and
                    $name -cnotmatch '^[a-z0-9_][a-z0-9_.-]{1,239}/[124]x/(color|masked|normal|response|relief)\.ktx$') {
                    throw 'Unexpected texture file name.'
                }
                $record=$files[$name]
                if($null -eq $record -or $entry.Length -ne [long]$record.Value[0] -or
                    $entry.Length -le 0 -or $entry.Length -gt 24MB -or $record.Value[1] -cnotmatch '^[0-9a-f]{64}$') {
                    throw 'Invalid texture payload size or checksum.'
                }
                $volumeBytes+=$entry.Length
                if($volumeBytes -gt 1750MB){throw 'The texture ZIP is too large.'}
                $target=Join-Path $stage $name
                [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($target)) | Out-Null
                $stream=$entry.Open()
                try {
                    $out=[IO.File]::Open($target,[IO.FileMode]::CreateNew)
                    try{$stream.CopyTo($out)}finally{$out.Dispose()}
                } finally{$stream.Dispose()}
                if((Get-FileHash -LiteralPath $target -Algorithm SHA256).Hash.ToLowerInvariant() -cne $record.Value[1]) {
                    throw 'A texture ZIP is incomplete or damaged.'
                }
            }
        } finally{$zip.Dispose()}
    }
    if((Get-Content -LiteralPath (Join-Path $stage 'index.tsv') -TotalCount 1) -cne 'OPENRUNE_TEXTURES_1'){throw 'Invalid texture table.'}
    [IO.Directory]::Move($stage,$destination)
    Write-Host 'Installed. Restart Open Rune, then choose WIP 2× or WIP 4× under Video, Textures.'
} finally {
    if(Test-Path -LiteralPath $stage){[IO.Directory]::Delete($stage,$true)}
}
