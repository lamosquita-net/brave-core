// Copyright (c) 2024 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// You can obtain one at https://mozilla.org/MPL/2.0/.

import '//resources/brave/leo.bundle.js';

import {CrLitElement, css} from '//resources/lit/v3_0/lit.rollup.js';
import type {
  CSSResultGroup,
  PropertyValues}
from '//resources/lit/v3_0/lit.rollup.js';

import {getHtml} from './cr_button.html.js';

export class CrButtonElement extends CrLitElement {
  static get is() {
    return 'cr-button';
  }

  declare $: {
    button: HTMLElement
    prefixIcon: HTMLSlotElement
    suffixIcon: HTMLSlotElement
  }

  static override get styles(): CSSResultGroup {
    return css`
      :host {
        display: inline-block;
        height: min-content;
      }

      :host(.cancel-button) {
        margin-inline-end: var(--leo-spacing-m);
      }

      leo-button {
        display: flex;
        width: 100%;
        height: 100%;
        align-items: center;
      }

      /* FlyWeb 3.3 (Titín, 04-12 and 05-12): every button is FlyWeb's
         orange with black text, in light and dark, and glows on hover and
         focus. Leo has no ::part, but its tokens are custom properties and
         inherit into its shadow DOM, so they are set here, on this button
         only. They honour Chromium's --cr-button-* properties, so pages
         that style cr-button (the FlySync pill) keep working. */
      leo-button:not([kind='plain']) {
        --fw-button-fill: var(--cr-button-background-color,
            var(--fw-orange, rgb(255, 153, 0)));
        --fw-button-glow: var(--cr-button-glow-color,
            rgba(255, 153, 0, .6));
        --fw-button-border: var(--cr-button-border-color, transparent);
        --leo-button-color: var(--fw-button-fill);
        /* Filled text. */
        --leo-color-white: var(--cr-button-text-color,
            var(--fw-on-accent, #000));
        /* Leo mixes the fill with the text colour on hover; same colour,
           so the fill does not change and only the glow shows. */
        --leo-color-text-primary: var(--fw-button-fill);
        --leo-effect-elevation-02: 0 0 12px 2px var(--fw-button-glow);
        --leo-effect-focus-state:
            0 0 0 2px var(--cr-focus-outline-color, var(--fw-focus-ring)),
            0 0 12px 2px var(--fw-button-glow);
        --leo-color-button-disabled: var(--cr-button-disabled-background-color,
            rgba(255, 153, 0, .4));
        --leo-color-text-disabled: var(--cr-button-disabled-text-color,
            rgba(0, 0, 0, .45));
        --leo-color-icon-disabled: var(--leo-color-text-disabled);
        /* Filled Leo buttons have no border: drawn here, under the button,
           only where a page asks for one. */
        border-radius: var(--leo-button-radius, var(--leo-radius-m));
        box-shadow: inset 0 0 0 1px var(--fw-button-border);
      }

      :host([disabled]) leo-button:not([kind='plain']) {
        --fw-button-border: var(--cr-button-disabled-border-color,
            transparent);
      }
    `;
  }

  override render() {
    return getHtml.bind(this)();
  }

  static override get properties() {
    return {
      disabled: {
        type: Boolean,
        reflect: true,
      },
      class: {
        type: String,
        reflect: true,
      },
      size: {
        type: String,
        reflect: true,
      }
    };
  }

  accessor disabled: boolean = false;
  accessor class: string = '';
  accessor size = 'small';

  private onClick_(e: Event) {
    if (this.disabled) {
      e.stopImmediatePropagation();
    }
  }

  override connectedCallback() {
    super.connectedCallback()
    this.addEventListener('click', this.onClick_)
  }

  override disconnectedCallback() {
    super.disconnectedCallback()
    this.removeEventListener('click', this.onClick_)
  }

  override updated(changedProperties: PropertyValues<this>) {
    super.updated(changedProperties);

    if (changedProperties.has('class')) {
      this.classChanged()
    }

    if (changedProperties.has('disabled')) {
      // TODO(petemill): This should be a $= binding but the leo-button
      // has a bug with treating it as a boolean attribute
      // https://github.com/brave/leo/issues/690.
      if (this.disabled) {
        this.$.button.setAttribute('isDisabled', '_')
      } else {
        this.$.button.removeAttribute('isDisabled')
      }
    }

    if (changedProperties.has('size')) {
      this.$.button.setAttribute('size', this.size)
    }
  }

  private classChanged() {
    // FlyWeb: all buttons are filled in orange (Titín, 05-12); before, only
    // .action-button was, and the rest were Leo outline (Brave blue).
    let kind = 'filled'

    // Avatar buttons should not have a border
    const avatar = this.classList.contains('avatar')
    if (avatar || this.classList.contains('plain')) {
      kind = 'plain'
    }

    // Avatar buttons should be round.
    if (avatar) {
      this.$.button.setAttribute('fab', '')
    }

    this.$.button.setAttribute('kind', kind)
  }

  // Shim for Chromium (CrRippleMixin API). FlyWeb: typed as HTMLElement
  // because this file is compiled in //brave/ui/webui/resources:build_ts,
  // which cannot depend on //ui/webui/resources/cr_elements (that target
  // depends on this one); callers type-check against Chromium's cr_button.
  getRipple(): HTMLElement { return null as unknown as HTMLElement }
  hasRipple() { return false }
}

declare global {
  interface HTMLElementTagNameMap {
    'cr-button': CrButtonElement;
  }
}

customElements.define(CrButtonElement.is, CrButtonElement);
