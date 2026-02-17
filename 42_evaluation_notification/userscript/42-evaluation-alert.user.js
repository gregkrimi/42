// ==UserScript==
// @name         42 Evaluation Alert
// @namespace    https://intra.42.fr/
// @version      1.0.7
// @description  Notifie des qu'une evaluation apparait sur l'intra 42
// @author       you
// @match        https://intra.42.fr/*
// @match        https://profile.intra.42.fr/*
// @match        https://profile-v3.intra.42.fr/*
// @grant        GM_notification
// @grant        GM_xmlhttpRequest
// @connect      api.telegram.org
// @connect      discord.com
// @connect      discordapp.com
// ==/UserScript==

(function () {
  "use strict";

  const CHECK_INTERVAL_MS = 30_000;
  const EVENT_STATE_KEY = "eval_alert_someone_event_state_v1";
  const EVENT_TTL_MS = 12 * 60 * 60 * 1000;
  const ALERT_CHANNELS = {
    desktop: true,
    telegram: {
      enabled: false,
      botToken: "",
      chatId: "",
    },
    discord: {
      enabled: false,
      webhookUrl: "",
    },
  };
  const KEYWORDS = ["someone"];
  const NORMALIZED_KEYWORDS = KEYWORDS.map((keyword) =>
    String(keyword || "").toLowerCase().trim()
  ).filter(Boolean);
  const BLACKLIST_PHRASES = [
    "pending evaluations",
		"PENDING EVALUATIONS",
		"PENDING EVALUATION",
    "pending evaluation",
  ];
  const MAX_SEEN = 250;
  const DEBUG = {
    enabled: true,
    verboseCandidates: false,
  };
  const LOG_PREFIX = "[42-eval-alert]";

  function debounce(fn, delayMs) {
    let timer = null;
    return () => {
      if (timer) clearTimeout(timer);
      timer = setTimeout(() => fn(), delayMs);
    };
  }

  function logInfo(...args) {
    if (!DEBUG.enabled) return;
    console.info(LOG_PREFIX, ...args);
  }

  function logDebug(...args) {
    if (!DEBUG.enabled) return;
    console.debug(LOG_PREFIX, ...args);
  }

  function logWarn(...args) {
    if (!DEBUG.enabled) return;
    console.warn(LOG_PREFIX, ...args);
  }

  function logError(...args) {
    console.error(LOG_PREFIX, ...args);
  }

  function shortText(text, maxLen = 140) {
    const clean = String(text || "").replace(/\s+/g, " ").trim();
    if (clean.length <= maxLen) return clean;
    return `${clean.slice(0, maxLen - 3)}...`;
  }

  function formatError(error) {
    if (!error) return "erreur inconnue";
    if (error instanceof Error) return error.message;
    if (typeof error === "string") return error;
    try {
      return JSON.stringify(error);
    } catch (_error) {
      return String(error);
    }
  }

  function redactUrl(url) {
    try {
      const parsed = new URL(url);
      const host = parsed.hostname.toLowerCase();

      if (host.includes("api.telegram.org")) {
        return `${parsed.origin}${parsed.pathname.replace(
          /\/bot[^/]+\//,
          "/bot<token>/"
        )}`;
      }

      if (host.includes("discord.com") || host.includes("discordapp.com")) {
        return `${parsed.origin}/api/webhooks/<id>/<token>`;
      }

      return `${parsed.origin}${parsed.pathname}`;
    } catch (_error) {
      return "<invalid_url>";
    }
  }

  function normalizeText(text) {
    return text.replace(/\s+/g, " ").trim().toLowerCase();
  }

  function canonicalizeForSignature(text) {
    return normalizeText(text);
  }

  function hashText(text) {
    let h = 2166136261;
    for (let i = 0; i < text.length; i++) {
      h ^= text.charCodeAt(i);
      h +=
        (h << 1) + (h << 4) + (h << 7) + (h << 8) + (h << 24);
    }
    return (h >>> 0).toString(16);
  }

  function extractCountdownMinutes(text) {
    const normalized = normalizeText(text);
    const match = normalized.match(
      /\b(in|dans)\s*(\d{1,3})\s*(m|mn|mins?|minute|minutes|h|hour|hours)\b/i
    );
    if (!match) return null;

    const value = Number(match[2]);
    if (!Number.isFinite(value)) return null;

    const unit = String(match[3] || "").toLowerCase();
    if (unit === "h" || unit === "hour" || unit === "hours") {
      return value * 60;
    }
    return value;
  }

  function getSomeoneEventKey(text) {
    const normalized = normalizeText(text);
    const anchorIndex = normalized.indexOf("someone");
    if (anchorIndex < 0) return "";

    const start = Math.max(0, anchorIndex - 80);
    const end = Math.min(normalized.length, anchorIndex + 160);
    const aroundSomeone = normalized.slice(start, end);
    const stable = aroundSomeone
      .replace(/\b(in|dans)\s*\d+\s*(m|mn|mins?|minute|minutes|h|hour|hours)\b/gi, "$1 <time>")
      .replace(/\b\d{1,2}[:h]\d{2}(?::\d{2})?\b/gi, "<time>")
      .replace(/\b\d+\b/g, "<n>")
      .replace(/\s+/g, " ")
      .trim();

    return hashText(stable);
  }

  function parseEventState() {
    try {
      const raw = localStorage.getItem(EVENT_STATE_KEY);
      if (!raw) return new Map();

      const arr = JSON.parse(raw);
      if (!Array.isArray(arr)) return new Map();

      const nowMs = Date.now();
      const state = new Map();
      arr.forEach((entry) => {
        if (!Array.isArray(entry) || typeof entry[0] !== "string") return;

        const payload = entry[1];
        if (!payload || typeof payload !== "object") return;

        const lastMinutes = Number(payload.lastMinutes);
        const maxMinutes = Number(payload.maxMinutes);
        const lastSeenAt = Number(payload.lastSeenAt);
        state.set(entry[0], {
          lastMinutes: Number.isFinite(lastMinutes) ? lastMinutes : null,
          maxMinutes: Number.isFinite(maxMinutes) ? maxMinutes : null,
          lastSeenAt: Number.isFinite(lastSeenAt) ? lastSeenAt : nowMs,
        });
      });

      return state;
    } catch (_error) {
      return new Map();
    }
  }

  function saveEventState(eventState) {
    const arr = Array.from(eventState.entries())
      .sort((a, b) => a[1].lastSeenAt - b[1].lastSeenAt)
      .slice(-MAX_SEEN);
    localStorage.setItem(EVENT_STATE_KEY, JSON.stringify(arr));
  }

  function pruneEventState(eventState, nowMs) {
    let changed = false;
    let removed = 0;

    eventState.forEach((value, key) => {
      const lastSeenAt = Number(value && value.lastSeenAt);
      if (!Number.isFinite(lastSeenAt) || nowMs - lastSeenAt > EVENT_TTL_MS) {
        eventState.delete(key);
        changed = true;
        removed += 1;
      }
    });

    if (removed > 0) {
      logDebug(`Nettoyage etat someone: ${removed} entrees supprimees.`);
    }
    return changed;
  }

  function shouldNotifyForEvent(previousState, currentMinutes) {
    if (!previousState) return true;
    if (currentMinutes === null || previousState.maxMinutes === null) return false;
    return currentMinutes > previousState.maxMinutes;
  }

  function containsKeyword(text) {
    const lower = text.toLowerCase();
    return NORMALIZED_KEYWORDS.some((keyword) => lower.includes(keyword));
  }

  function containsBlacklistedPhrase(text) {
    const lower = normalizeText(text);
    // Keep "someone" alerts even if the surrounding block contains
    // headings like "PENDING EVALUATIONS".
    if (containsKeyword(lower)) return false;
    return BLACKLIST_PHRASES.some((phrase) => lower.includes(phrase));
  }

  function extractFromLines() {
    const text = document.body ? document.body.innerText : "";
    if (!text) return [];
    const lines = text
      .split("\n")
      .map((line) => line.trim())
      .filter(Boolean);
    const candidates = [];

    for (let i = 0; i < lines.length; i++) {
      const line = lines[i];
      if (containsBlacklistedPhrase(line)) continue;
      if (!containsKeyword(line)) continue;

      const start = Math.max(0, i - 1);
      const end = Math.min(lines.length, i + 3);
      const context = lines.slice(start, end).join(" ");
      if (containsBlacklistedPhrase(context)) continue;
      candidates.push(context);
    }

    return candidates;
  }

  function extractFromLikelyCards() {
    const selectors = [
      "[data-testid*='evaluation']",
      "[class*='evaluation']",
      "[class*='Evaluation']",
      "[class*='correction']",
      "[class*='Correction']",
      "article",
      "section",
      "li",
    ];
    const seenText = new Set();
    const candidates = [];

    selectors.forEach((selector) => {
      document.querySelectorAll(selector).forEach((element) => {
        const raw = (element.textContent || "").trim();
        if (!raw || raw.length < 12 || raw.length > 500) return;
        if (containsBlacklistedPhrase(raw)) return;
        if (!containsKeyword(raw)) return;

        const normalized = normalizeText(raw);
        if (seenText.has(normalized)) return;
        seenText.add(normalized);
        candidates.push(raw);
      });
    });

    return candidates;
  }

  function getCandidates() {
    const merged = [...extractFromLikelyCards(), ...extractFromLines()];
    const unique = new Map();

    merged.forEach((text) => {
      const signatureText = canonicalizeForSignature(text);
      if (!signatureText) return;
      unique.set(hashText(signatureText), text);
    });

    const candidates = Array.from(unique.entries()).map(([signature, text]) => ({
      signature,
      text: text.replace(/\s+/g, " ").trim(),
    }));

    logDebug(
      `Analyse texte: ${merged.length} blocs bruts, ${candidates.length} candidats uniques.`
    );
    if (DEBUG.verboseCandidates && candidates.length > 0) {
      candidates.slice(0, 5).forEach((candidate, index) => {
        logDebug(
          `Candidat ${index + 1}:`,
          candidate.signature,
          shortText(candidate.text, 180)
        );
      });
    }

    return candidates;
  }

  function groupSomeoneCandidates(candidates) {
    const groups = new Map();

    candidates.forEach((candidate) => {
      const text = candidate.text;
      if (!containsKeyword(text)) return;

      const eventKey = getSomeoneEventKey(text);
      if (!eventKey) return;

      const minutes = extractCountdownMinutes(text);
      const existing = groups.get(eventKey);
      if (!existing) {
        groups.set(eventKey, { eventKey, text, minutes });
        return;
      }

      // Keep the highest minute observed in this scan for stable comparisons.
      if (minutes !== null && (existing.minutes === null || minutes > existing.minutes)) {
        existing.minutes = minutes;
        existing.text = text;
      }
    });

    return Array.from(groups.values());
  }

  function pushNotification(message) {
    const body = message.length > 180 ? `${message.slice(0, 177)}...` : message;
    logInfo(`Notification locale envoyee: ${shortText(body)}`);

    if (typeof GM_notification === "function") {
      GM_notification({
        title: "42 - Nouvelle evaluation detectee",
        text: body,
        timeout: 20_000,
      });
      return;
    }

    if ("Notification" in window && Notification.permission === "granted") {
      new Notification("42 - Nouvelle evaluation detectee", {
        body,
        tag: "42-evaluation-alert",
      });
    }
  }

  function postJson(url, payload) {
    const body = JSON.stringify(payload);
    const safeUrl = redactUrl(url);
    logDebug(`Envoi HTTP vers ${safeUrl}`);

    return new Promise((resolve, reject) => {
      if (typeof GM_xmlhttpRequest === "function") {
        GM_xmlhttpRequest({
          method: "POST",
          url,
          headers: { "Content-Type": "application/json" },
          data: body,
          onload: (response) => {
            if (response.status >= 200 && response.status < 300) {
              logDebug(`Envoi HTTP reussi (${response.status}) vers ${safeUrl}`);
              resolve();
              return;
            }
            const error = new Error(
              `HTTP ${response.status}: ${response.responseText || "request failed"}`
            );
            logWarn(`Echec HTTP vers ${safeUrl}: ${error.message}`);
            reject(error);
          },
          onerror: () => {
            logWarn(`Erreur reseau pendant l'envoi vers ${safeUrl}.`);
            reject(new Error("network error"));
          },
        });
        return;
      }

      fetch(url, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body,
      })
        .then((response) => {
          if (!response.ok) {
            logWarn(`Echec HTTP vers ${safeUrl}: HTTP ${response.status}`);
            throw new Error(`HTTP ${response.status}`);
          }
          logDebug(`Envoi HTTP reussi (${response.status}) vers ${safeUrl}`);
          resolve();
        })
        .catch(reject);
    });
  }

  async function sendTelegram(message) {
    const cfg = ALERT_CHANNELS.telegram;
    if (!cfg.enabled || !cfg.botToken || !cfg.chatId) {
      logDebug("Telegram ignore: desactive ou configuration incomplete.");
      return;
    }

    const url = `https://api.telegram.org/bot${cfg.botToken}/sendMessage`;
    const text = `[42 Alert] Evaluation detectee\n${message}\n${window.location.href}`;
    logInfo("Envoi Telegram en cours...");
    await postJson(url, {
      chat_id: cfg.chatId,
      text,
      disable_web_page_preview: true,
    });
  }

  async function sendDiscord(message) {
    const cfg = ALERT_CHANNELS.discord;
    if (!cfg.enabled || !cfg.webhookUrl) {
      logDebug("Discord ignore: desactive ou configuration incomplete.");
      return;
    }

    logInfo("Envoi Discord en cours...");
    await postJson(cfg.webhookUrl, {
      content: `[42 Alert] Evaluation detectee\n${message}\n${window.location.href}`,
    });
  }

  async function pushRemoteNotifications(message) {
    const results = await Promise.allSettled([
      sendTelegram(message),
      sendDiscord(message),
    ]);

    results.forEach((result, index) => {
      const channel = index === 0 ? "telegram" : "discord";
      if (result.status === "rejected") {
        // Keep monitoring even if one channel fails.
        logError(
          `Echec envoi ${channel.toUpperCase()}: ${formatError(result.reason)}`
        );
      } else {
        logDebug(`Envoi ${channel.toUpperCase()} reussi.`);
      }
    });
  }

  async function ensurePermission() {
    if (!("Notification" in window)) {
      logWarn("Ce navigateur ne supporte pas les notifications desktop.");
      return;
    }
    if (Notification.permission === "granted") {
      logDebug("Permission notifications desktop: deja accordee.");
      return;
    }
    if (Notification.permission === "default") {
      try {
        await Notification.requestPermission();
        logInfo(`Permission notifications desktop: ${Notification.permission}.`);
      } catch (_error) {
        // Ignore; fallback to GM_notification if available.
        logWarn("Impossible de demander la permission des notifications.");
      }
    } else {
      logWarn(`Permission notifications desktop: ${Notification.permission}.`);
    }
  }

  const eventState = parseEventState();
  let isChecking = false;

  async function checkNow() {
    if (isChecking) return;
    isChecking = true;
    logDebug("Analyse de la page demarree.");

    const candidates = groupSomeoneCandidates(getCandidates());
    try {
      let hasNew = false;
      const nowMs = Date.now();
      let shouldSaveState = pruneEventState(eventState, nowMs);

      for (const candidate of candidates) {
        const previousState = eventState.get(candidate.eventKey);
        const shouldNotify = shouldNotifyForEvent(previousState, candidate.minutes);

        const nextState = {
          lastMinutes:
            candidate.minutes !== null
              ? candidate.minutes
              : previousState
                ? previousState.lastMinutes
                : null,
          maxMinutes:
            candidate.minutes !== null
              ? Math.max(
                  candidate.minutes,
                  previousState && Number.isFinite(previousState.maxMinutes)
                    ? previousState.maxMinutes
                    : candidate.minutes
                )
              : previousState
                ? previousState.maxMinutes
                : null,
          lastSeenAt: nowMs,
        };
        eventState.set(candidate.eventKey, nextState);
        shouldSaveState = true;

        if (!shouldNotify) continue;

        hasNew = true;
        logInfo(
          `Nouvelle evaluation detectee (${candidate.eventKey}, ${candidate.minutes === null ? "sans minute" : `${candidate.minutes} min`}): ${shortText(
            candidate.text,
            180
          )}`
        );

        if (ALERT_CHANNELS.desktop) {
          pushNotification(candidate.text);
        }
        await pushRemoteNotifications(candidate.text);
      }

      if (shouldSaveState) {
        saveEventState(eventState);
      }
      if (!hasNew) {
        logDebug("Aucune nouvelle evaluation detectee.");
      }
    } finally {
      isChecking = false;
      logDebug("Analyse de la page terminee.");
    }
  }

  window.addEventListener("keydown", (event) => {
    if (event.altKey && event.shiftKey && event.code === "KeyE") {
      const testMessage = "Test notification activee (Alt+Shift+E).";
      logInfo("Test manuel declenche (Alt+Shift+E).");
      if (ALERT_CHANNELS.desktop) {
        pushNotification(testMessage);
      }
      pushRemoteNotifications(testMessage);
    }

    if (event.altKey && event.shiftKey && event.code === "KeyL") {
      const candidates = groupSomeoneCandidates(getCandidates());
      logInfo(
        `Diagnostic manuel (Alt+Shift+L): ${candidates.length} blocs someone detectes.`
      );
      candidates.slice(0, 10).forEach((candidate, index) => {
        logInfo(
          `Diagnostic ${index + 1}:`,
          candidate.eventKey,
          candidate.minutes === null ? "sans minute" : `${candidate.minutes} min`,
          shortText(candidate.text, 220)
        );
      });
    }
  });

  function startMonitoring() {
    const detectionMode = "someone-only (anti-spam countdown)";
    logInfo(
      `Surveillance activee sur ${window.location.hostname} (scan toutes les ${CHECK_INTERVAL_MS / 1000}s, ${NORMALIZED_KEYWORDS.length} mots-cles, mode ${detectionMode}, ${BLACKLIST_PHRASES.length} exclusions).`
    );
    checkNow();
    setInterval(checkNow, CHECK_INTERVAL_MS);

    if (document.body) {
      const observer = new MutationObserver(debounce(checkNow, 1500));
      observer.observe(document.body, { childList: true, subtree: true });
    }
  }

  ensurePermission().finally(() => {
    if (document.body) {
      startMonitoring();
      return;
    }
    window.addEventListener("DOMContentLoaded", startMonitoring, { once: true });
  });
})();
