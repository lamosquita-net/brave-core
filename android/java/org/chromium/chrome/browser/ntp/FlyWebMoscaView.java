/* Copyright (c) 2026 lamosquita. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at https://mozilla.org/MPL/2.0/. */

package org.chromium.chrome.browser.ntp;

import android.animation.ValueAnimator;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Matrix;
import android.graphics.Paint;
import android.graphics.drawable.Drawable;
import android.os.SystemClock;
import android.util.AttributeSet;
import android.view.View;

import org.chromium.build.annotations.NullMarked;
import org.chromium.build.annotations.Nullable;
import org.chromium.chrome.R;

import java.util.Random;

/**
 * FlyWeb: the fly that flies over the new tab page. Same route and formulas as on desktop
 * (components/brave_new_tab_ui/components/default/flyweb/mosca.tsx); in portrait the figure eight
 * stands up, below the cards.
 *
 * <p>Only the position and the rotation of this small view change while it flies, so the page is not
 * drawn again. It stops while it cannot be seen, and stays still on a perch when the system has
 * animations turned off (also in battery saver).
 */
@NullMarked
public class FlyWebMoscaView extends View {
    // x, y (0..1 of the page, in landscape) and 1 for a perch.
    private static final float[][] RUTA = {
        {0.539f, 0.625f, 0f},
        {0.508f, 0.500f, 0f},
        {0.453f, 0.412f, 0f},
        {0.352f, 0.375f, 0f},
        {0.234f, 0.369f, 0f},
        {0.133f, 0.381f, 1f},
        {0.086f, 0.438f, 0f},
        {0.047f, 0.537f, 0f},
        {0.035f, 0.650f, 0f},
        {0.055f, 0.775f, 0f},
        {0.109f, 0.875f, 0f},
        {0.195f, 0.925f, 0f},
        {0.297f, 0.931f, 0f},
        {0.406f, 0.900f, 0f},
        {0.484f, 0.838f, 0f},
        {0.531f, 0.750f, 0f},
        {0.539f, 0.562f, 0f},
        {0.547f, 0.412f, 0f},
        {0.578f, 0.312f, 0f},
        {0.648f, 0.237f, 0f},
        {0.734f, 0.215f, 0f},
        {0.812f, 0.231f, 0f},
        {0.852f, 0.275f, 0f},
        {0.859f, 0.331f, 0f},
        {0.845f, 0.412f, 1f},
        {0.867f, 0.481f, 0f},
        {0.906f, 0.562f, 0f},
        {0.928f, 0.675f, 0f},
        {0.914f, 0.775f, 0f},
        {0.859f, 0.850f, 0f},
        {0.781f, 0.887f, 0f},
        {0.711f, 0.894f, 0f},
        {0.648f, 0.850f, 0f},
        {0.602f, 0.775f, 0f},
        {0.566f, 0.700f, 1f},
    };

    private static final int PASOS = 40;
    private static final float VELOCIDAD_DP = 80; // Per second.
    private static final float VARIACION = 0.18f; // Each leg, up to 18 % slower or faster.
    private static final float ONDULACION_DP = 8;
    private static final float TEMBLOR_DP = 2;
    private static final float MIRA_DP = 22; // How far ahead it looks to find its heading.
    private static final float SALTARSE = 0.2f; // Probability of flying past a perch.
    private static final float RUMBO = -53; // Where the drawing faces: 0 is right.
    private static final long ALETEO_MS = 45;
    // On a perch it only sways slowly: no need for every frame.
    private static final long POSADA_MS = 66;
    private static final int ALAS_ARRIBA = 255;
    private static final int ALAS_ABAJO = 77;

    private final Random mAzar = new Random();
    private final Paint mPincel = new Paint(Paint.FILTER_BITMAP_FLAG | Paint.ANTI_ALIAS_FLAG);
    private final Runnable mPaso = this::paso;
    private final Matrix mMatriz = new Matrix();
    private final float mDensidad;

    private Bitmap @Nullable [] mCapas;

    // The route, sampled: distance along it and position of the centre of the fly, in pixels.
    private float[] mDistancia = new float[0];
    private float[] mX = new float[0];
    private float[] mY = new float[0];
    private final float[] mPosaderos = new float[3];
    private float mLargo;
    private int mAncho;
    private int mAlto;

    private boolean mVisible;
    private boolean mColocada;
    private boolean mVolando;
    private boolean mAlasAbajo;
    private long mUltimoMs;
    private double mAhora; // Seconds of flight, without the time it was hidden.
    private float mD;
    private float mDesde;
    private float mHasta;
    private double mInicio;
    private double mDuracion = 1;
    private double mPosadaHasta = 1.5;
    private double mPosadaDesde;
    private double mEnderezaDesde = -9;
    private float mAngulo;
    private float mGiro;

    public FlyWebMoscaView(Context context, @Nullable AttributeSet attrs) {
        super(context, attrs);
        mDensidad = getResources().getDisplayMetrics().density;
    }

    @Override
    public void onVisibilityAggregated(boolean isVisible) {
        super.onVisibilityAggregated(isVisible);
        mVisible = isVisible;
        removeCallbacks(mPaso);
        if (isVisible) {
            mUltimoMs = SystemClock.uptimeMillis();
            postOnAnimation(mPaso);
        }
    }

    @Override
    protected void onDetachedFromWindow() {
        mVisible = false;
        removeCallbacks(mPaso);
        super.onDetachedFromWindow();
    }

    @Override
    protected void onSizeChanged(int w, int h, int oldw, int oldh) {
        super.onSizeChanged(w, h, oldw, oldh);
        mCapas = null;
        if (w <= 0 || h <= 0) return;
        mCapas =
                new Bitmap[] {
                    capa(R.drawable.flyweb_mosca_debajo, w, h),
                    capa(R.drawable.flyweb_mosca_alas, w, h),
                    capa(R.drawable.flyweb_mosca_encima, w, h)
                };
    }

    private Bitmap capa(int id, int w, int h) {
        Bitmap bitmap = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
        Drawable drawable = getContext().getDrawable(id);
        if (drawable != null) {
            drawable.setBounds(0, 0, w, h);
            drawable.draw(new Canvas(bitmap));
        }
        return bitmap;
    }

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        // The matrix that takes the fly to its place only exists on screen: without it, before the
        // first step or in the thumbnail of the tab, the fly would be drawn in the corner.
        if (mCapas == null || !mColocada || !canvas.isHardwareAccelerated()) return;
        for (int i = 0; i < mCapas.length; i++) {
            mPincel.setAlpha(i == 1 && mAlasAbajo ? ALAS_ABAJO : ALAS_ARRIBA);
            canvas.drawBitmap(mCapas[i], 0, 0, mPincel);
        }
    }

    private static float curva(float a, float b, float c, float d, float t) {
        return 0.5f
                * (2 * b
                        + (c - a) * t
                        + (2 * a - 5 * b + 4 * c - d) * t * t
                        + (3 * b - a - 3 * c + d) * t * t * t);
    }

    private static float enX(float[] punto, boolean vertical, float ancho) {
        return ancho * (vertical ? 0.1f + (punto[1] - 0.2f) / 0.74f * 0.8f : punto[0]);
    }

    private static float enY(float[] punto, boolean vertical, float alto) {
        return alto * (vertical ? 0.42f + (punto[0] - 0.03f) / 0.9f * 0.48f : punto[1]);
    }

    /** Closed curve through the route, measured so that the fly keeps its speed along it. */
    private void medir(int ancho, int alto) {
        float fraccion = mLargo > 0 ? mD / mLargo : -1;
        mAncho = ancho;
        mAlto = alto;
        boolean vertical = alto > ancho;
        int n = RUTA.length;
        mDistancia = new float[n * PASOS];
        mX = new float[n * PASOS];
        mY = new float[n * PASOS];
        mLargo = 0;
        int posadero = 0;
        int k = 0;
        for (int i = 0; i < n; i++) {
            float[] a = RUTA[(i - 1 + n) % n];
            float[] b = RUTA[i];
            float[] c = RUTA[(i + 1) % n];
            float[] d = RUTA[(i + 2) % n];
            for (int j = 0; j < PASOS; j++, k++) {
                float t = (float) j / PASOS;
                mX[k] =
                        curva(
                                enX(a, vertical, ancho),
                                enX(b, vertical, ancho),
                                enX(c, vertical, ancho),
                                enX(d, vertical, ancho),
                                t);
                mY[k] =
                        curva(
                                enY(a, vertical, alto),
                                enY(b, vertical, alto),
                                enY(c, vertical, alto),
                                enY(d, vertical, alto),
                                t);
                if (k > 0) mLargo += (float) Math.hypot(mX[k] - mX[k - 1], mY[k] - mY[k - 1]);
                mDistancia[k] = mLargo;
                if (j == 0 && b[2] > 0) mPosaderos[posadero++] = mLargo;
            }
        }
        mLargo += (float) Math.hypot(mX[0] - mX[k - 1], mY[0] - mY[k - 1]);

        // First time, or the page changed size: start on a perch.
        mVolando = false;
        mAlasAbajo = false;
        mD = mPosaderos[0];
        for (float p : mPosaderos) {
            if (Math.abs(p / mLargo - fraccion) < Math.abs(mD / mLargo - fraccion)) mD = p;
        }
        mPosadaHasta = mAhora + 1.5;
        mPosadaDesde = mAhora;
        invalidate();
    }

    private int indice(float d) {
        d = ((d % mLargo) + mLargo) % mLargo;
        int bajo = 0;
        int alto = mDistancia.length - 1;
        while (bajo < alto) {
            int medio = (bajo + alto + 1) >> 1;
            if (mDistancia[medio] <= d) {
                bajo = medio;
            } else {
                alto = medio - 1;
            }
        }
        return bajo;
    }

    private float interpola(float[] valores, float d, int i) {
        d = ((d % mLargo) + mLargo) % mLargo;
        int s = (i + 1) % valores.length;
        float tramo = (s == 0 ? mLargo : mDistancia[s]) - mDistancia[i];
        float f = tramo > 0 ? (d - mDistancia[i]) / tramo : 0;
        return valores[i] + (valores[s] - valores[i]) * f;
    }

    private void despegar() {
        float cerca = Float.MAX_VALUE;
        float segundo = Float.MAX_VALUE;
        for (float p : mPosaderos) {
            float falta = p - mD % mLargo;
            if (falta <= 1) falta += mLargo;
            if (falta < cerca) {
                segundo = cerca;
                cerca = falta;
            } else if (falta < segundo) {
                segundo = falta;
            }
        }
        float tramo = mAzar.nextFloat() < SALTARSE ? segundo : cerca;
        float velocidad =
                VELOCIDAD_DP * mDensidad * (1 + (mAzar.nextFloat() * 2 - 1) * VARIACION);
        mAngulo += mGiro;
        mGiro = 0;
        mEnderezaDesde = mAhora;
        mDesde = mD;
        mHasta = mD + tramo;
        mInicio = mAhora;
        mDuracion = tramo / velocidad;
        mVolando = true;
    }

    private void posar() {
        mVolando = false;
        mD = mHasta % mLargo;
        mPosadaDesde = mAhora;
        mPosadaHasta = mAhora + 2.5 + mAzar.nextFloat() * 4.5;
        mGiro = (mAzar.nextBoolean() ? 1 : -1) * (35 + mAzar.nextFloat() * 115);
        if (mAlasAbajo) {
            mAlasAbajo = false;
            invalidate();
        }
    }

    private void paso() {
        if (!mVisible || !(getParent() instanceof View)) return;
        View pagina = (View) getParent();
        int ancho = pagina.getWidth() - pagina.getPaddingLeft() - pagina.getPaddingRight();
        int alto = pagina.getHeight() - pagina.getPaddingTop() - pagina.getPaddingBottom();
        if (ancho <= 0 || alto <= 0) {
            postDelayed(mPaso, POSADA_MS);
            return;
        }
        if (ancho != mAncho || alto != mAlto) medir(ancho, alto);

        long ms = SystemClock.uptimeMillis();
        // A long stop is not flown afterwards: it goes on from where it was.
        mAhora += Math.min(ms - mUltimoMs, 100) / 1000.0;
        mUltimoMs = ms;
        boolean quieta = !ValueAnimator.areAnimatorsEnabled();

        float x;
        float y;
        float rotacion;
        if (mVolando && !quieta) {
            float f = (float) Math.min(1, (mAhora - mInicio) / mDuracion);
            mD = mDesde + (mHasta - mDesde) * f * f * (3 - 2 * f);
            int i = indice(mD);
            float px = interpola(mX, mD, i);
            float py = interpola(mY, mD, i);
            float mira = mD + MIRA_DP * mDensidad;
            int j = indice(mira);
            float rumbo =
                    (float)
                            Math.toDegrees(
                                    Math.atan2(
                                            interpola(mY, mira, j) - py,
                                            interpola(mX, mira, j) - px));
            // It straightens up in 0.4 s after taking off, turning the short way.
            float endereza = (float) Math.min(1, (mAhora - mEnderezaDesde) / 0.4);
            float diferencia = (((rumbo - mAngulo + 540) % 360) + 360) % 360 - 180;
            mAngulo = endereza < 1 ? mAngulo + diferencia * endereza : rumbo;
            x = px + (float) Math.sin(mAhora * 23) * TEMBLOR_DP * mDensidad;
            y =
                    py
                            + (float) (Math.sin(f * Math.PI) * Math.sin(mAhora * 2.1))
                                    * ONDULACION_DP
                                    * mDensidad
                            + (float) Math.cos(mAhora * 19) * TEMBLOR_DP * mDensidad;
            rotacion = mAngulo - RUMBO;
            boolean abajo = (ms / ALETEO_MS) % 2 == 1;
            if (abajo != mAlasAbajo) {
                mAlasAbajo = abajo;
                invalidate();
            }
            if (f >= 1) posar();
        } else {
            int i = indice(mD);
            x = interpola(mX, mD, i);
            y = interpola(mY, mD, i);
            float falta = 1 - (float) Math.min(1, (mAhora - mPosadaDesde) / 0.6);
            rotacion = mAngulo - RUMBO + mGiro * (1 - falta * falta * falta);
            if (!quieta) {
                rotacion += (float) Math.sin(mAhora * 1.3) * 6;
                if (mAhora > mPosadaHasta) despegar();
            }
        }
        // Not setTranslationX() and setRotation(): each call would tell accessibility services that
        // the page changed.
        mMatriz.setRotate(rotacion, getWidth() / 2f, getHeight() / 2f);
        mMatriz.postTranslate(x - getWidth() / 2f, y - getHeight() / 2f);
        setAnimationMatrix(mMatriz);
        if (!mColocada) {
            mColocada = true;
            invalidate();
        }

        if (quieta) return;
        if (mVolando || mAhora - mPosadaDesde < 0.6) {
            postOnAnimation(mPaso);
        } else {
            postDelayed(mPaso, POSADA_MS);
        }
    }
}
