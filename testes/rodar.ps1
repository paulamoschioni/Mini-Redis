# apaga os dados de testes anteriores, pra começar do zero
Remove-Item dados.txt, listas.txt -ErrorAction SilentlyContinue

# "digita" a entrada.txt no mini-redis e guarda as respostas na saida.txt
Get-Content entrada.txt | ..\mini-redis.exe > saida.txt

# compara com a foto
if ((Get-Content saida.txt -Raw) -eq (Get-Content esperado.txt -Raw)) {
    Write-Host "TODOS OS TESTES PASSARAM" -ForegroundColor Green
} else {
    Write-Host "ALGO MUDOU:" -ForegroundColor Red
    Compare-Object (Get-Content esperado.txt) (Get-Content saida.txt)
}