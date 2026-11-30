# Vozes pt-PT · falas para rever

Mod «Vozes portuguesas» (etapa 1). Cumprimentos curtos, como os originais do jogo (1,5 a 3 s). Português europeu do séc. XVII, sem arcaísmo forçado. Cada papel tem 6 falas; o jogo escolhe uma ao acaso.
A coluna «alias» diz que cumprimentos do jogo cada papel substitui nas personagens de nação Portugal.

## 1. Soldado da guarda (alias: soldier_common, Gr_Soldier, Gr_Guard, soldier_arest)
1. ★ Alto! Quem vem lá?
2. Circule, circule, não pare aqui.
3. Em nome d'El-Rei, identifique-se.
4. Tenho os olhos em vós, forasteiro.
5. Nada de espadas desembainhadas na vila!
6. Que quereis? Despachai-vos.

## 2. Oficial da marinha (alias: Gr_Commander_off, Gr_military, off_*)
1. ★ Capitão. Seja breve, a esquadra espera por mim.
2. Às ordens da Coroa de Portugal.
3. O mar não perdoa os descuidados, capitão.
4. Fale, que o meu quarto de vigia vai começar.
5. Honra às quinas, capitão.
6. Deus guarde Vossa Mercê.

## 3. Mercador (alias: tra_common, Gr_Commander_tra)
1. ★ Bons dias! Tenho fazenda da melhor.
2. Açúcar, tabaco, pau-brasil. Que deseja?
3. Preço justo, palavra de mercador.
4. Ah, um capitão! Cheira-me a negócio.
5. Entre, entre, ver não custa nada.
6. Pague a pronto e faço-lhe um abatimento.

## 4. Cidadão (alias: cit_common, townman, noble_male)
1. ★ Deus vos dê bons dias, senhor.
2. Bom dia.
3. Que calor faz hoje, valha-me Deus!
4. Precisa de alguma coisa?
5. Novo por estas bandas, não?
6. Com licença, que tenho mais que fazer.

## 5. Cidadã (alias: Gr_Woman_Citizen, tra_woman_common, noble_female)
1. ★ Ai, que susto me pregou!
2. Bom dia, senhor capitão.
3. Deus o acompanhe.
4. Diga, mas seja breve, que tenho o lume aceso.
5. Não é de cá, pois não?
6. Ande, ande, que a minha mãe está à janela.

## 6. Pirata (alias: pirat_common, Gr_MiddPirate, Gr_EvilPirate)
1. ★ Fala depressa, ou vais ao fundo!
2. Ora, ora, que temos aqui?
3. Rum primeiro, conversa depois.
4. Não gosto da tua cara, marujo.
5. Ouro à vista, rapaziada!
6. Ou pagas uma rodada, ou o Diabo que te leve.

## 7. Companheiro de taberna (alias: Gr_Tavern_Mate)
1. ★ À nossa! E à de quem paga!
2. Senta-te, amigo, que a pinga é boa.
3. Mais um copo e conto-te tudo.
4. Paga uma rodada e somos irmãos.
5. Ó taberneiro, mais vinho!
6. Viste a moça do balcão? Hein?

## 8. Oficial do jogador (alias: Gr_Officer, Gr_questOfficer)
1. ★ Às suas ordens, meu capitão.
2. Pronto para o que der e vier.
3. Capitão, aguardo instruções.
4. Diga, capitão.
5. A tripulação está pronta.
6. Para onde rumamos, capitão?

## 9. Contrabandista (alias: Gr_Smuggler Agent, Gr_Smuggler_OnShore)
1. ★ Fale baixo, as paredes têm ouvidos.
2. Psst! Aqui, longe dos guardas.
3. Fazenda sem selo d'El-Rei. Interessa?
4. Eu não o vi, e Vossa Mercê não me viu.
5. À noite, na enseada. Não se atrase.
6. Quem o mandou cá?

## 10. Governador (alias: spa_gov_common nas colónias portuguesas → por_gov_common)
1. ★ Que assunto o traz à minha presença, capitão?
2. Bem-vindo à casa do governo.
3. Sou o governador desta praça. Que pretende?
4. Fale. O tempo d'El-Rei é precioso.
5. Portugal não esquece quem o serve bem.
6. Sente-se, capitão. Sejamos breves.

## Notas para a revisão
- «Vossa Mercê» para os de cima e os de fora, «tu» entre piratas e na taberna.
- «Fazenda» = mercadoria (uso da época). «Quarto de vigia» = turno a bordo.
- Faltam por decidir: taberneiro (Gr_Barmen), prostituta (whore), padre (Gr_padre), mendigo (Gr_poorman), capitão do porto (portmans), agiota (Gr_bankeer). Ficam com a voz original até haver falas.

## Revisão pt-PT (2026-11-26)
- Revisto para português europeu: sem «você», sem gerúndio progressivo («estou fazendo»), sem vocabulário brasileiro. Única mudança: «tenho que fazer» → «tenho mais que fazer».
- Amostras seguras em pt-PT: piper_tugao, piper_voz3, piper_voz4, sopro_ref_tugao, sopro_ref_voz4 (o Sopro declara «European Portuguese»), kokoro_eupt_tuga. A kokoro pf_dora (timbre brasileiro) foi retirada.

## Plano do overlay (etapa 2, à espera da aprovação das vozes)
- Nações com voz própria: França (1, francês), Espanha (2, castelhano), Holanda (3, neerlandês) e Portugal (5, pt-PT, só se MAX_NATIONS > 5). Inglaterra (0) e piratas (4) ficam com as vozes originais em inglês.
- Áudio em `RESOURCE\Sounds\Voice\DL_Nations\<fr|es|nl|pt>\` (WAV 16 bits mono 44,1 kHz, como os originais).
- Aliases `DLV_<nação>_<papel>` num ficheiro próprio `RESOURCE\INI\aliases\DL_Vozes_alias.ini` (o jogo já tem o `max.ini` ao lado do `sound_alias.ini`, logo lê mais de um ficheiro; confirmar no primeiro teste).
- Um patch ao `PROGRAM\dialog.c`, em `DialogPlayGreeting`: pela nação de quem fala e pelo `greeting` vanilla (tabela papel ← alias), toca `DLV_<nação>_<papel>`; sem correspondência fica o original. O atributo `greeting` não muda, o save fica limpo.
- Funciona sem o New Nation: Portugal; a parte portuguesa só liga com a nação 5.
- Falas: FALAS.md (pt), FALAS_FR.md, FALAS_ES.md, FALAS_NL.md.

# Papéis da vila (2026-11-27) · NPCs fixos das cidades
Os números 11 a 20 são iguais em todas as línguas. Chave do overlay entre parênteses retos.

## 11. Taberneiro [taberneiro] (alias: Gr_Barmen)
1. ★ Entre, capitão! Que vai ser?
2. Vinho, rum ou cerveja? Aqui há de tudo.
3. Há quarto lá em cima, se precisar de cama.
4. Sente-se, que eu já o atendo.
5. Por aqui corre muita conversa. Quer saber alguma?
6. Fiado não se faz, capitão. Pague primeiro.

## 12. Criada da taberna [criada] (alias: Gr_officiant)
1. ★ Bem-vindo, senhor. Que lhe trago?
2. Um momento, que já vou.
3. O vinho de hoje é dos bons.
4. Mãos quietas, se faz favor!
5. Mais alguma coisa, senhor?
6. O patrão está ao balcão.

## 13. Mestre do estaleiro [estaleiro] (alias: Gr_shipyarder, Gr_shipyarderA)
1. ★ Bem-vindo ao estaleiro, capitão.
2. Esse casco já viu melhores dias, hein?
3. Madeira boa e mãos firmes, é o que aqui há.
4. Vem reparar o navio ou comprar um novo?
5. Cuidado com o breu, que ainda está quente.
6. Um bom navio leva tempo, capitão.

## 14. Agiota [agiota] (alias: Gr_bankeer)
1. ★ Dinheiro a juro, capitão? Fale.
2. Bom dia. Vem pagar ou vem pedir?
3. Aqui tudo se assenta no livro, capitão.
4. O ouro não dorme, e eu também não.
5. Juro justo, para quem paga a horas.
6. Sente-se. Falemos de dinheiro.

## 15. Padre [padre] (alias: Gr_Church, Gr_padre, monk)
1. ★ A paz do Senhor esteja convosco, meu filho.
2. Deus vos abençoe.
3. Vindes confessar-vos, meu filho?
4. A casa de Deus está aberta a todos.
5. Uma esmola para a igreja, capitão?
6. Rezai, meu filho, que o mar é traiçoeiro.

## 16. Capitão do porto [porto] (alias: portmans)
1. ★ Capitania do porto. Que deseja?
2. O seu navio está registado, capitão?
3. Ancoradouro há, mas paga-se.
4. Os papéis, capitão, se faz favor.
5. Teve bons ventos na viagem?
6. Tenho aqui a lista de todos os navios.

## 17. Funcionário (armazém, cofre) [funcionario] (alias: official)
1. ★ Diga ao que vem, que tenho muito que despachar.
2. Assine aqui, se faz favor.
3. Tudo tem o seu registo, capitão.
4. Sem papéis não há nada a fazer.
5. O armazém só abre a quem tem contrato.
6. Bom dia. Em que posso servi-lo?

## 18. Mendigo [mendigo] (alias: Gr_poorman)
1. ★ Uma esmolinha, pelo amor de Deus!
2. Senhor capitão, um real para um pobre...
3. Deus lho pague, meu senhor.
4. Não como desde ontem, senhor.
5. Eu vejo tudo o que se passa nesta vila.
6. Uma moedinha, e conto-lhe o que ouvi.

## 19. Rapariga do bordel [rapariga] (alias: whore)
1. ★ Olá, marinheiro. Sozinho esta noite?
2. Anda cá, que eu não mordo.
3. Tens ouro? Então temos conversa.
4. Que olhos tão tristes, capitão.
5. Lá em cima é mais sossegado.
6. Não sejas tímido, querido.

## 20. Dona do bordel [madame] (alias: hostess)
1. ★ Bem-vindo à minha casa, capitão.
2. As minhas meninas são as melhores da ilha.
3. Aqui paga-se adiantado, querido.
4. Discrição é o que não falta nesta casa.
5. Procura companhia, capitão?
6. Nada de brigas cá dentro, entendido?

Também ligados a papéis já existentes: Gr_Hovernor → governador, Gr_Costal_Guards → soldado, town_sailor → cidadão. O lojista usa tra_common (mercador), já estava ligado.
