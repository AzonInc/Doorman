import { css } from "lit";

export default css`
  :host {
    display: flex;
    flex-direction: column;
    min-height: 100dvh;
    box-sizing: border-box;
    margin: 0;
    padding: 0;
  }
  header {
    flex-shrink: 0;
  }
  esp-entity-table {
    flex: 1;
    min-height: 0;
  }

  .bg-orbs {
    position: fixed;
    inset: 0;
    pointer-events: none;
    z-index: 0;
  }
  .bg-orbs::before {
    content: '';
    position: absolute;
    top: -130px;
    left: -90px;
    width: 520px;
    height: 520px;
    border-radius: 50%;
    background: radial-gradient(circle, rgba(146, 105, 254, 0.3) 0%, transparent 70%);
    filter: blur(40px);
  }
  .bg-orbs::after {
    content: '';
    position: absolute;
    top: 90px;
    left: 200px;
    width: 300px;
    height: 300px;
    border-radius: 50%;
    background: radial-gradient(circle, rgba(80, 30, 200, 0.2) 0%, transparent 70%);
    filter: blur(40px);
  }
  @media (min-width: 641px) {
    .bg-orbs::before {
      top: -180px;
      left: -120px;
      width: 800px;
      height: 800px;
      filter: blur(60px);
    }
    .bg-orbs::after {
      top: 60px;
      left: auto;
      right: -120px;
      width: 600px;
      height: 600px;
      filter: blur(60px);
    }
  }


  * {
    box-sizing: border-box;
  }
  h1 {
    font-size: 16px;
    font-weight: 600;
    line-height: 1.2em;
    margin-block: 0;
  }
  header {
    padding: 0 24px;
    display: flex;
    justify-content: space-between;
    align-items: center;
    gap: 15px;
    height: 64px;
    position: sticky;
    top: 0;
    z-index: 50;
    background-color: var(--glass-bg);
    backdrop-filter: blur(12px);
    -webkit-backdrop-filter: blur(12px);
    border-bottom: 1px solid rgba(127, 127, 127, 0.15);
  }
  /* ── Confirmation dialog and restart overlay ── */
  .modal-backdrop {
    position: fixed;
    inset: 0;
    z-index: 200;
    display: flex;
    align-items: center;
    justify-content: center;
    padding: 16px;
    background-color: rgba(0, 0, 0, 0.5);
    backdrop-filter: blur(6px);
    -webkit-backdrop-filter: blur(6px);
    animation: modal-fade 0.18s ease both;
  }
  .modal {
    width: 100%;
    max-width: 380px;
    padding: 24px;
    border-radius: 16px;
    border: 1px solid rgba(127, 127, 127, 0.16);
    /* One step lighter than the page, so the dialog reads as raised. */
    background-color: color-mix(in srgb, var(--c-bg, #1b1b1f) 95%, white);
    box-shadow: 0 32px 80px -12px rgba(0, 0, 0, 0.65);
    animation: modal-pop 0.2s cubic-bezier(0.25, 0.46, 0.45, 0.94) both;
  }
  .modal-head {
    display: flex;
    align-items: center;
    gap: 10px;
  }
  .modal-icon {
    flex-shrink: 0;
    display: flex;
    color: #9269fe;
  }
  .modal--danger .modal-icon {
    color: #f14158;
  }
  .modal h2 {
    font-size: 16px;
    font-weight: 600;
    line-height: 1.3;
    letter-spacing: -0.01em;
    margin: 0;
  }
  .modal p {
    font-size: 13px;
    line-height: 1.6;
    margin: 10px 0 0;
    opacity: 0.6;
  }
  .modal-actions {
    display: flex;
    justify-content: flex-end;
    gap: 8px;
    margin-top: 24px;
  }
  .modal-btn {
    display: inline-flex;
    align-items: center;
    justify-content: center;
    height: 34px;
    margin: 0;
    padding: 0 16px;
    border-radius: 9px;
    border: 1px solid rgba(127, 127, 127, 0.22);
    background: transparent;
    background-image: none;
    color: currentColor;
    font-family: inherit;
    font-size: 13px;
    font-weight: 500;
    text-transform: none;
    letter-spacing: normal;
    cursor: pointer;
    transition: background-color 0.15s ease, border-color 0.15s ease, transform 0.1s ease;
  }
  .modal-btn:hover {
    background-color: rgba(127, 127, 127, 0.1);
  }
  .modal-btn:active {
    transform: scale(0.97);
  }
  .modal-btn:focus-visible {
    outline: 2px solid rgba(146, 105, 254, 0.6);
    outline-offset: 2px;
  }
  .modal-btn--primary,
  .modal-btn--danger {
    border-color: transparent;
    color: #fff;
  }
  .modal-btn--primary {
    background-color: #7f56f0;
  }
  .modal-btn--primary:hover {
    background-color: #9269fe;
  }
  .modal-btn--danger {
    background-color: #d9364b;
  }
  .modal-btn--danger:hover {
    background-color: #f14158;
  }
  .restart-bar {
    position: relative;
    height: 3px;
    margin-top: 24px;
    border-radius: 999px;
    overflow: hidden;
    background: rgba(127, 127, 127, 0.16);
  }
  .restart-bar > div {
    position: absolute;
    top: 0;
    bottom: 0;
    width: 35%;
    border-radius: 999px;
    background: #9269fe;
    animation: restart-bar-slide 1.4s ease-in-out infinite;
  }
  .restart-bar--done > div {
    left: 0;
    width: 100%;
    animation: none;
  }
  @keyframes restart-bar-slide {
    from { left: -35%; }
    to   { left: 100%; }
  }
  @keyframes modal-fade {
    from { opacity: 0; }
    to   { opacity: 1; }
  }
  @keyframes modal-pop {
    from { opacity: 0; transform: translateY(6px) scale(0.98); }
    to   { opacity: 1; transform: translateY(0) scale(1); }
  }
  @media (prefers-reduced-motion: reduce) {
    .modal-backdrop,
    .modal {
      animation: none;
    }
    .restart-bar > div {
      left: 0;
      width: 100%;
      animation: none;
      opacity: 0.5;
    }
  }
  @media (max-width: 415px) {
    .modal-actions {
      flex-direction: column-reverse;
    }
    .modal-btn {
      height: 40px;
    }
  }

  infobox {
    background-color: rgba(146, 105, 254, 0.08);
    padding: 10px max(12px, calc((100% - 960px) / 2 + 12px));
    display: flex;
    align-items: center;
    gap: 14px;
    font-size: 13px;
  }
  infobox.danger {
    background-color: rgba(244, 63, 94, 0.08) !important;
    border-top-color: rgba(244, 63, 94, 0.2) !important;
  }
  infobox.warning {
    background-color: rgba(234, 179, 8, 0.08) !important;
    border-top-color: rgba(234, 179, 8, 0.2) !important;
  }

  .infobox-install-btn {
    margin-left: auto;
    flex-shrink: 0;
    display: inline-flex;
    align-items: center;
    gap: 6px;
    padding: 6px 14px;
    border-radius: 8px;
    border: 1px solid rgba(146, 105, 254, 0.35);
    background: rgba(146, 105, 254, 0.12);
    color: #9269fe;
    font-family: inherit;
    font-size: 12px;
    font-weight: 500;
    cursor: pointer;
    text-transform: none;
    letter-spacing: normal;
    transition: background 0.15s, border-color 0.15s;
  }
  .infobox-install-btn:hover {
    background: rgba(146, 105, 254, 0.22);
    border-color: rgba(146, 105, 254, 0.55);
  }
  .infobox-dismiss {
    margin-left: auto;
    flex-shrink: 0;
    display: flex;
    align-items: center;
    justify-content: center;
    width: 28px;
    height: 28px;
    padding: 0;
    margin-right: 0;
    border: none;
    border-radius: 6px;
    background: none;
    color: currentColor;
    opacity: 0.4;
    cursor: pointer;
    text-transform: none;
    letter-spacing: normal;
  }
  .infobox-dismiss:hover {
    opacity: 0.75;
    background: rgba(127, 127, 127, 0.12);
  }

  infobox iconify-icon {
    color: #9269fe;
    flex-shrink: 0;
  }
  infobox.danger iconify-icon {
    color: #f14158 !important;
  }
  infobox.warning iconify-icon {
    color: #da8b17 !important;
  }


  a {
    color: #9269fe;
  }
  a:visted {
    color: #9269fe;
  }
  header iconify-icon {
    font-size: 2rem;
    color: rgba(127, 127, 127, 0.5);
    transition: color 0.2s;
  }
  header #logo {
    color: rgba(127, 127, 127, 0.6);
    display: flex;
    align-items: center;
    transition: color 0.2s;
  }
  header #logo:hover {
    color: #9269fe;
  }
  header .title {
    flex-grow: 1;
    min-width: 0;
  }
  header .title h1 {
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
  }
  header .title div {
    font-size: 11px;
    opacity: 0.45;
    margin-top: 3px;
    white-space: nowrap;
    overflow: hidden;
    text-overflow: ellipsis;
  }
  header .status {
    display: flex;
    align-items: center;
  }
  header .status iconify-icon {
    font-size: 1.4rem;
  }
  .connected {
    color: #9269fe;
  }
  esp-logo {
    float: left;
    line-height: 1em;
    font-size: initial;
  }
  form {
    display: flex;
    justify-content: space-between;
    background-color: rgba(127, 127, 127, 0.05);
  }
  form .btn {
    margin-right: 6px;
  }
  .description-row {
    background-color: rgb(146 105 254 / 20%);
    border-radius: 0px 10px 0 0;
    display: flex;
    align-items: center;
    flex-direction: row;
    transition: all 0.3s ease-out 0s;
    min-height: 40px;
    position: relative;
    box-shadow: 0px 2px 3px -2px #000000ab;
  }
  .description-row > :nth-child(1) {
    flex: 0 0 48px;
    color: #9269fe;
    line-height: 40px;
    text-align: center;
  }
  .description-row > :nth-child(2) {
    flex: 1 1 40%;
    margin-left: 8px;
    margin-right: 8px;
    min-width: 100px;
    padding: 15px 0px;
  }
  .description-row iconify-icon {
    vertical-align: middle;
  }
`;
