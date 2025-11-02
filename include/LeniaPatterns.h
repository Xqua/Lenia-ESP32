/**
 * @file LeniaPatterns.h
 * @brief Lenia pattern catalog from the original collection
 * @details Famous Lenia lifeforms with their parameters
 */

#pragma once

#include "Config.h"
#include <cstdint>

namespace Lenia {

/**
 * @struct Pattern
 * @brief Lenia pattern with parameters
 */
struct Pattern {
    const char* name;
    const char* description;
    uint8_t radius;        // R
    float mu;              // μ (growth center)
    float sigma;           // σ (growth width)
    uint8_t time_steps;    // T
    const char* rle;       // Run-length encoded pattern string
};

/**
 * @brief Pattern catalog from Lenia collection
 * All patterns use R=13, k=bump4 from official Lenia-LifeForms.js
 */
namespace Catalog {

    // RLE strings from Python animals.json (ASCII format)
    constexpr const char* RLE_ORBIUM_UNICAUDATUS = "7.MD6.qL$6.pKqEqFURpApBRAqQ$5.VqTrSsBrOpXpWpTpWpUpCrQ$4.CQrQsTsWsApITNPpGqGvL$3.IpIpWrOsGsBqXpJ4.LsFrL$A.DpKpSpJpDqOqUqSqE5.ExD$qL.pBpTT2.qCrGrVrWqM5.sTpP$.pGpWpD3.qUsMtItQtJ6.tL$.uFqGH3.pXtOuR2vFsK5.sM$.tUqL4.GuNwAwVxBwNpC4.qXpA$2.uH5.vBxGyEyMyHtW4.qIpL$2.wV5.tIyG3yOxQqW2.FqHpJ$2.tUS4.rM2yOyJyOyHtVpPMpFqNV$2.HsR4.pUxAyOxLxDxEuVrMqBqGqKJ$3.sLpE3.pEuNxHwRwGvUuLsHrCqTpR$3.TrMS2.pFsLvDvPvEuPtNsGrGqIP$4.pRqRpNpFpTrNtGtVtStGsMrNqNpF$5.pMqKqLqRrIsCsLsIrTrFqJpHE$6.RpSqJqPqVqWqRqKpRXE$8.OpBpIpJpFTK!";

    constexpr const char* RLE_ORBIUM_IGNIS = "8.DPXUD$5.pFqMqRpTpW2qBqDpXB$4.HrHsLrVqFpTpJXpCpSqMsL$3.UpWrSrAqCpKQA3.SqPsV$2.pBqAqEqApSpIpN6.CsS$.EpWqApIQpBqVrNqL7.wO$.pIqCXB2.rP2sUqF6.U$.pXpR4.sEuBuKtW7.uJ$PqHpA4.rTuTvNvMtL6.qR$DqSO5.vDwLwUwI7.pN$.tHK5.uUxBxUxWtF6.qK$.vCO5.LxM2yOxT6.qG$2.pN6.uE3yOsN4.SpU$2.wU6.CxQ2yOvWqJ3.pSpK$2.H7.tU2xTwSuGrGpUqAqER$3.tL6.rLwDwPwBvAtGrQqUpQ$3.CqS5.qXuTvHuJtJsJrFpWR$4.pJqC3.IrJtNtJsFrEqKpOS$5.pCqGpNpMqErKrXrIqHpNpDPC$6.HpNqAqGqJqEpOpDPKA$8.EPSQNIC!";

    constexpr const char* RLE_ORBIUM_BICAUDATUS = "13.pK$14.qV$6.VpA.MpEpKpITqV$4.BpPpNrIrEqDpWpOpLpUqNvT$4.IqRrNsPsKqHJ3.GqOuC$4.TrLsTrPrLpS6.uUD$3.SpWqNrBqLpRqPqE6.vA$2.FpTpMLpHqPqHrVsPrS5.qUqA$K.pCpRG.ErFsRsVuSuPqN4.CrR$pA.pTU3.rWuBuRvXwTwKpF4.rCH$.tPqHH3.qFvAwUwVyJyKwNL2.DqLR$.pGsGA4.vPxSyDxE2yOuHS.XqJT$2.xIE4.sCyHyOvLvRyFxCsGpVpXqGP$2.VsU4.DxQyOvVuSwDwQuBrMqSqCF$3.vG5.tEyKwVvIvKvMtVrXqTpM$4.sU4.qFvDwMvNuUuDsUrKqDO$4.qCrDJ2.pPsKuGuHtOsQrNqKpC$5.pTqTpVpNqFrJsGsKrVrDqFpFD$6.QqCqJqPqVqXqRqHpOTC$8.LWpFpEXPG!";

    constexpr const char* RLE_ORBIUM_BICAUDATUS_IGNIS = "8.HK$6.rBqTrRrLF2M$6.rSqHpBsMpO2pMpIW.pC$4.HRrMpPpVpSpMLDJpCpJpT$3.NpEpLqBpETF5.UpU$O.LpKWH.pD2.qQ5.pJqS$2.pIV3.rJqIpTtBpE5.vU$.XpQ4.sOsQqRtJtO5.sS$.tLpI4.tDuArQsOvGX4.RJ$.sCR4.rXuJrCqVvEtJ5.qB$2.M4.qAwGsIqFvJxW5.qE$2.sH5.yHuGpOtKyKqU3.JpS$2.tC5.wNwBsCtGvXsX3.pLW$2.qG5.sSvOtNtJuLtTqFPpCqCB$3.qT4.qRuLtXtMtWuBsKqTqGpF$3.pEpU3.qVuAuBtDsWsOrMqKpK$4.pHqEpPqCrQsSsGrAqBpRpLVC$5.NpRqDqJqGpPpBROK$7.J2ROKGA!";

    constexpr const char* RLE_S1S = "5.pGQ$6.sUsDqRR$4.VpXrJwKvNtXrW$2.ApVrGrWsIwKyOyDwTuNO$2.qArOrIqIpPpTxH2yOyIvKqG$rVpIrNrJpH4.xP3yOvFqWA$sKvNsKqE5.pI4yOuHqPC$sNxBuMpD5.JuN3yOwXsUpN$sGxFyOT5.pCtIyF3yOuKqUH$rPwXyOxT5.qKtSxS3yOvIrQT$pQwK2yOtWXJXqHsGuWxW3yOvPsApC$.vQ3yOuVsLsGsXuMwOyK3yOvHrVpC$.rKyK3yOxEwBwCwXyE3yOxQuMrJU$.WvC5yOyM5yOwFtJqOL$2.rVwO9yOwWuMsApOC$2.pLtBwK6yOyJwQuTsQqLP$3.qHsWvEwUxTyCxRwWvRuGsNqSpA$3.HqBrUtHuGuPuLtVsXrSqIXB$4.DpDqEqW2rIqWqGpJN$6.ENTUPHA!";

    constexpr const char* RLE_PG1A = "8.O2pATKA$7.pLqSrMrSrPrCqHpGH$6.pIrOtHuKvAvCuRtUsOqTpB$5.qXtSvWxNyFyL2yOxSwKuLsApMA$3.rJuFvUxBxXyM6yOxSvJsIpJ$2.qOtKvOxGyH9yOxQvErRU$.pCsJvDxGyL2yOwVvBuTvBvNwJxHyCyDwVtXqKE$.qXuEwTxBuBqR2.OpRqUrArPtDvHxBxIvLrXW$pDsRqDrMrIpH4.JpNqLqJqWsUvPxDwGtEpRA$pQ.qHrKqGD5.XqDqRqTsAuTwVwPtUqHE$.GqMrFpN6.XqFrLrRsQvDxDwWuFqPI$.IqNrCpO5.ApMqUsHtNuRwPxTxCuFqPJ$2.qDrGqHJ4.VqNsFuBwIyB2yOxAtUqKI$2.pIrBrGpTF2.UqWtDvKxL4yOwLtEpXF$2.CqGrTrWqXtXvGwVyE6yOyBvKsEpLC$3.pArPyE11yOwLtWrCW$4.sGwOxWyM7yOyBwKuMsGqAJ$4.rDtKvKwRtMwC4yOxDvPuCsKqPpAA$9.GvByOxUwEuRtGrUqMpFE$10.rCtUuItMsEqVpUXE$10.pTrFrHqNpQVIA$10.C2MGB!";

    constexpr const char* RLE_H3S = "9.BG2LID$7.GXpSqIqOqMqFpRpEPE$5.DXqGrOsOtEtHtEsUsKrXrJqPpRTC$4.JpPrKtFuQvMvUvWvX2wAvVvMuRtLrUqCO$3.KqBsEuMwJxNyByI6yOyHwKuErUpRH$2.FpXsKvDxO11yOxIuLrUpRI$2.pKsBvCyE12yOwDtCqQWB9.O$.KrBuHxV4yOyM2yGyM4yOyCuRsNrLpUA9.pEqKpHF$.pKsSwO4yOyFwXwGwJxCyC8yOxOuHrPpWpARNLG2.tArSqLpKXB$.qMuI5yOwEuHtRtWuRwBxO9yOxHuMsTrVrKrBqRqKpWtFuFsSrJqOqM$.rJvO4yOxLtJrQrGrLsGtKvAwWyI7yOyGvSuAsSsBrQ2rOrNsEwNuWtJsHrVpA$BrXwK4yOvKqOpDQVpLqMrVtNvNxFyG2yOwMvGuOtQsLrGqEpLpFpIqArBrWyGwWvHuAtJrC$.sCwRyK3yOtLB5.JpNrBsOtS3.BOSMD5.QqKyCyHxAvPuTsXQ$.rSwJxVyL2yOsP25.JvQyOyGxBwEuMqC$.qXvMwVxT2yOtO26.tP2yOyBxHvQrC$.pTuFvPwNxVyOvWX14.pPpB9.tH3yOyCwHrQ$.HsNuFvBwLxXyBrEpLLB.CJXpRqFqEpOUpJvUwBuPsVrDpQL4.pCuN3yOyNwJrU$2.qNsRtIuQwHxSrVrMqVqKqJqTrPsUuKwGyG5yOyDwSuUtArMqKpTpPqDrSwO4yOvVrN$2.JrGrOsQuEvSrPrDrKrPrVsHtBuFwF9yOxQvVuHtCsIsDsRuPyH4yOuVqU$3.pUpWqQrWtJsNpApNpVqEqLqSrNtAvQ9yOyCwRvMuSuQvJxG4yOxOtMpV$4.GRpQqWsD8.pCrDtRwFyByOyHyG3yOyIxQ2xDxT5yOvLrVU$7.LpMP9.ASqJsPvN6yOyMyN5yOwPtEqEB$19.FpLrNuFxH12yOwUtUrAS$19.MqDsKvAxP10yOyDwGtTrGpE$19.GpPrOtSvRxGyFyOyLyDxTxNxKxDwLvCtDqXpEB$20.GpJqSsDtEtUuHuNuRuVuXuUuKtKrWqGUA$22.FUpNqFqUrJrVsFsHsCrJqJpFH$25.FPpBpL2pQpJUG$28.ACB!";

    constexpr const char* RLE_2GA2V = "12.pIqMrGrLrGqOpSTB$8.rXvR8yOyLwDtGqEE$5.pDwS14yOwDrXV$4.vOxW16yOwXsWpXG$2.pSuFxCyL18yOvEsFpXTG5B$.TsFvOyB21yOxMuNsRrSrNrSsMtBsRrGpFB$.pNtJwVyL8yOvBsCrXuPyI12yOyGyD4yOwXtJpN$.qRuUxW7yOsC6.uSyB18yOyIsRE$.sFwLyL6yO9.pPuUxP18yOwFpI$VuAxR6yOqM11.qTvMyD18yOqW$qMvMyI6yOrLB11.VuIxUyL17yOsC$rVwQ7yOtVpN2JOLB7.qHuXxCwVvOuNuFuSvRwQxJyD9yOsK$sUxH7yOxCrQqMrA2rQqRQ6.qJuPuXsFT8.sP8yOrI$tJxM7yOxHrGqOrQsRtDsPpX6.vTyIwSqE10.pA8yOB$tLxM7yOqW.EpDqHqWqMJ5.qR2yOyLqR11.pU7yOxM$sWwXyL6yO13.tG3yOB12.vJ6yOxUqM$rVvWyB5yOsC13.yD2yOxJ14.6yOxRvB$qCuCwSyByL3yOpX13.yB2yOuC5.GqEqMpKE3.B6yOxJuNL$.rQuNwIxPyL2yOsPJ11.rXxWyLxWpF5.pAsKtGsHqML2.pNyI5yOxCtTqH$.LrQtVvRxEyIyOwSrXV10.vM2yIwA7.rAsWtBrXqHpIqEtG6yOwQsWpF$3.qRsUuXwXyIyOyBuUsWsHsFrNqHVB2.vT3yOvE7.BpPqRqWqTrVvM7yOwFrV$4.pDrQuIwSyI8yOxHvMxM4yOyL11.pDtT7yOyLvOqT$6.qOtQwNyD15yOB11.uC7yOyGuSpP$7.pFtBwIxW2yIyGyDyGyL8yOxJrAJ9.yD7yOxPtQE$8.GtGwVyDxRvRvMwS2wXwQwDvGvJxM4yOxWtJpS7.8yOwNsC$10.rNtJsHpP2.L2pKO.pDsUwQyL5yOtVpN4.pS7yOyBuXqC$23.rXwDxUyGyL3yOxEsMqOqMrXuU6yOyLwQsR$24.pAvBwXxPyD4yOyBxHyB4yO2yLyGxCuFpU$26.pDtDxEyGyL5yOyIyBxRxPxMxEwIuKqW$28.sKxMyDyBxUxPxEwQwAvOvGvEuXuItBqO$28.VtTwSwFuUtTtBsKrXrQ2rNrDqHQ$30.pUqCT!";

    constexpr const char* RLE_V4 = "13.rSvBxR2yOyBuNrLG$11.BsFwAyL5yOyD2tLqJG2.T$5.BpFpIJ2.rXwNyOtGpI2.qJuXxRxHuUwAtLrApXqCqE$4.TrLsFrApA.sRxEwIrS6.qCsMuAuIxMvOtDsFsH$3.pItDuSuKsFqCvGyLyIpU8.EVqHsMyOwXuXuFuN$2.pDtLwIwXwDtGxU2yOJ4.sMwNyLsPE3.ErQyOxUwNwFpN$.GsPwNyByOxUxW2yOpD4.pUvT3yOrD5.uSyOyGxUvB$.qTvRxW5yOwS5.rLyGwVtQxRuS5.pUyI2yOyL$BtTxMyG5yO6.rX2yOvEwDuF4.pAqJvM3yOpK$pFwIyLxWyL3yOyI6.pN2yOxWuKqT2.pUqWrQsRvExW2yOqW$qMyLyOxJxPxHxCwSwF8.OpFJ3.tBuAuKvBwIxE2yOrG$rD2yOxCwIvBuKuAtD3.JpDO8.wFwSwXxHxPxJyOyLqM$qT2yOxUvEsRrSrApU2.qTuKxU2yOpN6.yI3yOyLxWyIwIpF$pI3yOvJqJpA4.uIwAvG2yOrX6.5yOyDxJtTB$.yI2yOyDpU5.uUxPtQwXyGrL5.xC5yOxUvRqT$.vBxRyGyOuP5.rG3yOvTpU4.pD2yOxWxUyOxWwNsPG$.pKwDwNxRyOrNE3.EsRyLwNsM4.J2yOxUtGwFwXwItLpD$2.uKuFuXwXyOsKqHTE8.pSyIyOvJqEsFuKuStDpI$3.sHsCtDvOxHuFtVsKqC6.rQwIwXsUBpArAsHrNT$3.qEqCpXrAtLvWuUxExMuUqH2.pItGyOwNsC2.JpIpFB$4.Q2.JqMtOtLyD5yOyLwAsFB$10.LrNuPyD2yOxPvBrS!";

    constexpr const char* RLE_3R4S = "20.2B$16.JpUrIsHsPsMrVqTpNJ$14.GqRuPyD5yOxMvEsMpSB$13.pPtV11yOuXqWG$11.pFsMxW13yOwNrNG$8.GpNsCwL16yOxCrD$5.EpIqWtDwI19yOwApP$4.pUsUvOyL11yOyIwXwIxCyI6yOsWB$3.rVxE13yOyBuIqTpXrXvTyL5yOwXpD$2.sH11yOyL3yOuS4.rQxJ6yOrD$.pU9yOyLwLvBvMxE2yOrV5.wD6yOtVB$.xU8yOxWsWQ.qRwD2yOrXpI4.vT6yOxJpF$L8yOyDrV4.4yOvMrSpSTpSxE7yOrL$vG7yOyGuP4.V6yOxHuSxC8yOuNL$xP5yOxPwQwLqH3.ByD10yOxMxP5yOyBqJ$wL4yOyItGsWuCpIrIrXsKuI11yOuAtTwV5yOtJL$uPyI3yOuU.VrAtT14yOyB2.sRyD4yOwXqO$sKxM3yOqR3.15yOrS3.wI5yOtVT$pKvTyL2yOrG2.pN8yO2yL5yOO3.uI5yOyDrD$.tBxE2yOwVpS.vJ8yOwFwX5yOrA3.tG6yOuIJ$.pNuKxR2yOvJpPxPyL6yOxWtOwA5yOwNqJB.tV6yOxRpI$2.qOuPxW2yOuUyLwSxHyI4yOyIuI7yOwAqC.vEyI6yOqC$3.qEuPyI2yOyIsKsFuUyB13yOsPqTvBxH6yOqE$4.pXwA2yOxM2.pAvR13yOsHsKsMvG6yOpF$5.sHyIyOvR3.sW13yOqJpDTtT6yO$6.wQyOvB3.rI6yOyLxPxUyL2yOuC3.vG5yOxR$6.tO2yOpD2.rS5yOyBtLrLsMvExJxU2.BpN6yOpF$6.pPxRyOtOB.tT4yOyLqR3.rNwVwIrLsKuC5yOyLxJ$7.vJ2yOrD.uUyB3yOsP4.tD9yOyBvWpS$7.sMyLyOwQVuCvMwVxMvO4.V6yOyLyIxUwFtGpF$7.pXxW2yOvWsUrXtGuIpN.EpFsR3yOyBwSwAvOvEuKsUpX$7.EwX3yOtLqMrQtLqEsWvT3yOxUuSrNpP2pDV$8.vM3yOyLuIwDyG4yOxUuPqC$8.tBxP8yOyGvEqM$8.pIuSxR6yOxMsU$9.qCuCwQxUyGyIxWwIrN$10.GrItJuIuFsWpF!";

    constexpr const char* RLE_K4S = "9.GL2OGB$6.BpPrIsM2tDsPrVqTpPO$5.pKsRvRyD4yOxHvRtVrVpUE$4.qEuS10yOwFtLqRJ$3.OuF6yOyL5yOxHuCqTE$3.sFyG3yOxEuCtDtTvJxHyL3yOxHtQpX$2.pPwX3yOsC3.BqHtBvWyG3yOwIsFO$2.uP3yO7.pIsMvRyG2yOyLuFpS$.qMyI2yO9.pPtBwN3yOvWrA$.vGyOwN4.qJsHrQqEB2.qTuNyB2yOxCrSB$pPxMyOpN3.yLwSqMpUrIrA2.TsUxC2yOxRsFG$sHyGvEJ2.xWxC3.GrXL2.rQwL2yOxRsCE$sUxEtVJ.tVuXpN4.sPO2.qWwN2yOxErN$rIvRuFpFrIqRsHpU3.pDtT3.rAxP2yOvWqM$pItTuUwFqMrAsFrQpD2.yBqE3.tG3yOuApF$.tVyGwFvMtBrVrXsHtQyOsK3.ByG2yOxUrQB$.sWtVyLyOvBqTpFvJwDpD4.yB3yOuCpF$2.tBxCyOvJpDqWqM5.4yOwAqE$2.qTuUwVuAsRTB.BLsW4yOwLqM$3.rGsHvWuAsUsCsPuI4yOxHuNpX$4.2sCuIvMwSyLyOyLxWvWtJqOB$6.qJsKuKuStTsHpP$7.B!";

    constexpr const char* RLE_2D6R = "11.JtByOyDwNtTqE$9.EtO4yOyDwDsUO$8.VuU6yOyLwVtQpD2.EpIqJqCG$7.GsMyL9yOxWuUrGpUsUvTxUxPtG$7.pFtLyL19yOO$7.VsW4yOyIwFsWpPErI11yO$7.qM6yOwIrI3.qCxM9yOxW$6.rG7yOxMsF3.JuF4yOyL4yOxMrN$2.2pSqHtJyG7yOyItG3.GtT4yOxPxR3yOwNsW$2.tTuFvWyL2yOvEtLuUyD2yOyLtJ3.LuI3yOyBvMuU3yOvJqR$.wQxHxW3yOrL2.pArVvTxUtB4.BsW2yOyGvMrVqEwD2yOuNG$.yL4yOuI4.BpD8.sCxHuSqT2.pA2yOuP$tQ4yOyBqW21.2yOwA$xP4yOwStVrIO18.O2yOyI$yL4yOyDxPwSvErQ16.ErG3yOqEG$xC8yOxE15.pNsFwN3yOvWrGpA$uK9yO14.qOwA6yOvRsF$rLxE7yOvB14.uI8yOwDL$VsPuN4yOxPuAqJ14.vE9yOpN$.pAqC3yOxErIQ15.tLxCyDyI2yL4yOqC$3.wA2yOsMB17.rAtOvEwLyD4yOpK$3.sW2yOpX20.qJuN5yO$3.rQ2yOsK3.pKtD16.wV5yO$3.rQyByOxU2.rDvRyGyOsM6.qCsPqEB3.sP3yOyIyDqO$2.EsMxP2yOsPsHvTyI2yOxJpX4.wV2yOwLrXpNpDrV2yOyLwVvTvM$2.qEtVxU2yOxJwIyB3yOxEpX3.qWxP4yOxE3yOyDuNsCrQ$3.vMyG3yOyI4yOwSpP3.qJwX7yOyDrX$3.wN9yOyLqR3.pIvOyL6yOqE$4.10yOvJpD2.pKuPxW5yOrA$4.pA11yOxPtVuIwIyD4yOvGqMB$5.OwX3yOwNwQ13yOwAqO$7.qRuCuKsMpUBpAsUvWyB8yOuCO$9.JL4.pFtBwIyI5yOuXO$16.pNtGwLyG3yOrG$17.pU2rSqC!";

    constexpr const char* RLE_4Q5S = "22.GpKqCpKJ$20.JrXuFuUuKtDqWpA$19.pXwQxHxCxJxHvWtTrQpUO$18.pPyOxHvOwXyLyOyLwIuPtBrQqHpDG$18.yOvTrQtGwN4yOyDwQvGtTsKrDpUO$17.yOuP2.sCxE7yOxWwQvBtDqTO$16.yOwD3.tD6yOyL4yOwXtOqHE$15.2yO4.yL4yOwXvTwDxJ4yOwNsRpN$14.wLyO4.uX4yOvEqWqMrSuUxW4yOvMsHpP$13.pIyL4.qO4yOxU3.GsMwV4yOxHuPsMqEG$12.pDyL5.2yOyL2yO5.qWvOyG3yOwLuSuAtBrGpIE$12.yO5.5yOsK5.pXuNwXxJwXvJ2tDtVuPuAsRrGpUL$11.yO5.6yO6.qJtQtVsWrGpDpIrGtVwDwSwAuStBqWQ$10.yO5.5yOyL5.BqTuFsKT4.pUvE3yOyBvWtGqME$9.yOpK4.yI4yOvW5.sCvTyOyBV5.pSwV5yOvErXpD$8.pSyO5.4yOsK5.uAyGyLyOwDO5.qTwX5yOwVtDqEB$8.yO5.4yOpN6.2yOxCyOuK6.qOwLyL5yOuPrIT$7.yO5.4yOqJ6.yD4yO7.qOvBwNxExRyG2yOwSsUqCB$6.yLE4.uS3yOwA6.tQ4yO7.BrDrQrNrSsCuSxM2yOvBrNpF$5.qWvT5.4yO6.pP3yOyI6.qEsRvJrV5.vEyIyOxRtTrDpIB$5.yO5.yI3yOpI5.rGyOyI2yO6.rIxJ2yOrI5.tJyG2yOwVuFsCpS$4.yOpU4.4yOsR4.EvWyDuUvOyOqO6.yOyGxMyOqR5.tT4yOyGvJrXO$3.yOxP3.O4yOxE5.yOxRqJqCuNyO6.yDyOvRyDxHpF4.GyB5yOyBtTV$2.wLyO3.qC5yO5.yDyO2.VxCsM5.tL4yOuF5.8yOuUQ$2.yO3.pU2yOyL2yO5.pUyOqW2.uKyLJ5.4yOuP4.pX5yOxPwNxCyOuUB$.yOpS2.B5yOpU5.xJyOpPQvWyOqC4.rL4yOrD4.pK5yOwAsFqWuPyOtJ$tQwDqHJQ5yOwF5.tGyOvErSyByL4.QvOxRwAxWyOrX5.2yOxM2yOxMG2.vByOpD$uNuKtDsP6yO5.pI2yOtT2yO5.yOwAqTsFxWyO5.tB5yO4.yOwQ$qTuIwF6yO6.yOyGrXyDyOpS4.yIyO2.rNyOE5.xH4yO4.vEyO$pItO2wFwIxE2yO6.2yOGsMyOxH4.qJyOJ2.wAvW5.rL4yOpU3.pFyO$.rNrQrLsHvOyOwN5.xUyOE.wQyOO4.yIwSG.tByOpX5.xW3yOtV4.yO$4.pSuNyIqT4.sUyDuNqRxWyOsU4.yByOsPpXvJyOtO5.4yOyL4.yOrL$4.LtOsUrVO3.uXyDtLyBxEsW3.B2yOwFtJ2yOsU4.L5yO4.uSyO$6.qJsFrLqEpIuAyLsRtGsHpS4.2yOvGsC2yOrX4.B5yO5.yO$7.qOrSsHvRyOxCpN6.tLyOtV.yGyOqE5.vO4yO5.yO$8.OqJvWxMtTO6.xEyO.sPyOtV5.J4yO5.wXqH$9.qJrXrNrVpU5.qEwXsRsC2yO6.4yO5.pXyO$11.JpXrG5.qHvTwS2yO6.4yO6.yO$13.qWqE4.qJsUyGxP6.4yOpI5.yO$13.QqRqWqJpSqWrSxJuX6.4yOuN5.yO$15.pDqEsPvWyOvT6.xR4yO5.yO$17.rIwAyLrQ5.uU2yOyByOsH4.yOqE$16.GqOtLuKrV5.2yOyD2yOB3.uXvB$17.GqCpNsHpX3.5yOrI3.vGwF$20.rGsK2rN5yOxJ3.tTyO$20.JqWtB3yI3yO3.pKyO$22.tTuAuNwAyGyOtJ3.yO$22.VpAqJtVxMyOrN2OyO$24.OsUwQvEtLsWyO$24.BsKtLsWtGxHtV$25.rNqMqCtLqR$25.B!";

    constexpr const char* RLE_4Q5G = "22.pFtLvMwAvWvRvMvRwDvEpU$17.pFuSxR15yOxCpI$13.J8yOwDrDpFqEtBwS9yOxRqH$10.vB5yOwXrAQ13.rIwA5yOtOL$8.5yOwIL18.pNuNyB4yOtVT$5.wA5yOuSpSB11.TpUpXT4.qCtTwXyL3yOyGsFE$4.5yOxEtVrSpXQ4.rLxR11yOwSuSuXwIxUyL4yOuSpP$2.tTyG6yOyBwQuP28yOwFqT$.rLwX38yOxHrQB$.uFxM26yOyDwQxJxW9yOsRJ$pUuNwSxWyL10yOxCvBtGQ11.E3.qHvMyG5yOuKpD$pUtDuPvTxEyL6yOqH23.tVyG4yOxUqR$.pSrAsRvMyD4yO27.vE5yOuFG$3.qMuXyI2yO29.qWxR5yOqR$3.qEvW2yOL10.qCvWxPxEwVuNsFsCtVwLyI2yOtDB4.rVxE5yOvEE$3.rLxEyOrS8.tQxP15yOvBG3.sMxJ6yOqO$3.tByBxCpS5.21yOsH3.tBxP3yOyL2yOtT$3.uCyGvWpS3.wF22yOuKL2.sWxM6yOwFO$3.uKyGwLqW2.uK7yOvBuUxJ2yOwXrIE4.3yOyGsMG2.rAwX6yOxMpS$3.tL2xUtGOrIwS5yOqT15.qOqWT4.vB6yOxUqM$3.rLwSyOwFuItBuXxM3yOrA23.qWyD5yOxHqO$3.pAuSyGyOwSpPpDrNuPtV26.wA5yOwDqE$4.sHxJyOtD12.sKyG2yOuCG4.sCwLvRT5.sM5yOuUpN$4.pXwFyOrQ7.L3.uS6yOwDrGrLuAwX2yOxUpP4.pXxR4yOtVpA$5.uXyOsH5.rD15yOyG4yOuNL3.pFwL4yOtJL$5.tVxWtT4.uX22yOwSqE2.qHvT4yOtBG$5.sKxJvTpN2.LyD7yOyL5yOuFpI3.rNxP4yOuUsCsMvW4yOsPB$5.qRwVxWtGG.tOyL5yOT14.EwF2yOyDvWvGwX4yOrV$5.pIvMyLxRrGrDuSxR4yOG17.wLyOyIxRxMyI4yOqR$6.tVxU2yOvEsFtDvGxHuI19.rSwSyGyL5yOxUpK$6.rQwL2yOvJ14.tJ2wD7.qRwDyI6yOuFG$6.JuFyDyOtO11.rIvRyI4yOyI5.tDxE7yOqW$7.qTwLyOxUpD5.vR13yOwIsFrSuAwV7yOuAO$8.tBxWyOuAG3.17yO2yL7yOvTpU$8.EuSyLyOuKqCT9yOqME.rD13yOwFqMB$9.pSwA11yOyLJ5.11yOwNqOB$10.rNxC9yO8.rI9yOwXqMB$11.uNyL3yOxWqW11.uS8yOwIqE$11.sUyG3yOrS9.sCwAyI8yOtVpI$11.rQxH3yOqM4.qH13yOuPqOB$12.uAxJ8yOpN8.BTpFQ$13.pStVwXyI2yOwV!";

    constexpr const char* RLE_3D6I = "9.TqNrUsRyOyLwNuGsLqQ$8.pXtGvTyM4yOyKxLwLvN$6.sL14yOpBC$4.rRvQyN15yOsIpL$3.sHvOyI9yOtMsLxX4yOwQtNpT$2.qLwLyK9yOvV2.sH5yOxPtOL$2.xW4yOuHuI4yOyFrX2.rN7yOqW$.C4yOtW2.qGrCyKxVpP4.xD7yO$.sK4yOtS4.FA5.wO7yOwP$pMvJ4yOyMqD10.sTwGxK5yOwXsC$rHwP5yOO13.pFqBwL2yOxOsX$rRxC5yOvC15.qQ2yOyJuD$rB6yOvII14.rQ3yOwA$rJ4yOxDrOpM14.sC4yOyF$xX4yOrP14.pSsCyB4yOsI$vR3yOrP14.IvN6yOrG$tXyH2yOqO15.uW5yOxLrU$sVxM2yOwHqApK13.F5yOwTrI$sBwX5yOyGwXtG10.pLyL4yOvKpO$.wR7yOwW5.DK4.tN4yOsJ$2.7yOxD4.pVyLyOsIqD2.tX4yOD$2.rI7yOrD2.rQ5yOuEuG4yOxU$2.MtWyE5yOsC2.vR9yOyJwHqB$3.pVtSwX4yOyAsLtJ9yOyHvLsE$4.pNsK16yOvQrQ$5.CpB14yOsO$8.vJwGxIyJ5yOwGtQqG$9.qPsJuEwMyLyOtAsCqSW!";

    // Working species only - Orbium & Scutium
    constexpr Pattern ALL_PATTERNS[] = {
        {"Orbium unicaudatus", "Single-tail glider", 13, 0.15f, 0.018f, 10, RLE_ORBIUM_UNICAUDATUS},
        {"Orbium unicaudatus ignis", "Fiery single-tail", 13, 0.11f, 0.0144f, 10, RLE_ORBIUM_IGNIS},
        {"Orbium bicaudatus", "Double-tail glider", 13, 0.15f, 0.0168f, 10, RLE_ORBIUM_BICAUDATUS},
        {"Orbium bicaudatus ignis", "Fiery double-tail", 13, 0.10f, 0.0096f, 10, RLE_ORBIUM_BICAUDATUS_IGNIS},
        {"Scutium solidus", "Solid shield", 13, 0.29f, 0.045f, 10, RLE_S1S}
        // Disabled (need tuning):
        // {"Gyropteron arcus", "Arched wing spinner", 13, 0.283f, 0.0481f, 10, RLE_PG1A},
        // {"Helicium solidus", "Solid spiral", 13, 0.35f, 0.078f, 10, RLE_H3S},
        // {"Aerogeminium volitans", "Flying twin", 18, 0.32f, 0.066f, 10, RLE_2GA2V},
        // {"Kronium solidus", "Solid crown", 18, 0.24f, 0.0435f, 10, RLE_K4S},
        // {"Tetravolvium", "Four-volver", 18, 0.24f, 0.042f, 10, RLE_V4},
        // {"Hexadentium rotans", "Rotating six-tooth", 18, 0.27f, 0.039f, 10, RLE_2D6R}
    };

    constexpr uint8_t PATTERN_COUNT = sizeof(ALL_PATTERNS) / sizeof(Pattern);

} // namespace Catalog

} // namespace Lenia
